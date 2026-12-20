
namespace aoc{

  //GRID

  template<class T, class number_t, class Identifier>
  Grid2D<T, number_t, Identifier>::Grid2D(){
  }

  template<class T, class number_t, class Identifier>
  Grid2D<T, number_t, Identifier>::Grid2D(const grid_t& init_grid){

    this->grid = init_grid;

  }

  template<class T, class number_t, class Identifier>
  Grid2D<T, number_t, Identifier>::Grid2D(
                                const std::function<T(number_t, number_t)>& func,
                                const std::vector<number_t>& rowlengths
                              ){

        this->grid.clear();

        for(number_t y = 0; y < rowlengths.size(); y++){

          number_t rlength = rowlengths[y];

          std::vector<T> vec;

          for(number_t x = 0; x < rlength; x++){
            vec.push_back( func(x, y) );
          }

          this->grid.push_back(vec);
        }

  }

  //identifier function


  //general functions
  template<class T, class number_t, class Identifier>
  number_t Grid2D<T, number_t, Identifier>::height() const {
    return static_cast<number_t>(this->grid.size());
  }

  template<class T, class number_t, class Identifier>
  number_t Grid2D<T, number_t, Identifier>::width(const number_t row_index) const {
    return static_cast<number_t>(this->grid[row_index].size());
  }

  template<class T, class number_t, class Identifier>
  Identifier Grid2D<T, number_t, Identifier>::to_id() const{
    return to_id_function((*this));
  }

  template<class T, class number_t, class Identifier>
  void Grid2D<T, number_t, Identifier>::from_id(const Identifier& id) {

    clear();
    from_id_function((*this), id);
  }

  template<class T, class number_t, class Identifier>
  std::tuple<
              typename Grid2D<T, number_t, Identifier>::to_id_function_t,
              typename Grid2D<T, number_t, Identifier>::from_id_function_t
            >
  Grid2D<T, number_t, Identifier>::set_id_functions(
                    const typename Grid2D<T, number_t, Identifier>::to_id_function_t& to_id_f,
                    const typename Grid2D<T, number_t, Identifier>::from_id_function_t& from_id_f
                  ){

    std::tuple<
                typename Grid2D<T, number_t, Identifier>::to_id_function_t,
                typename Grid2D<T, number_t, Identifier>::from_id_function_t
              > prev_functions = std::make_tuple(
                                                  [&](const Grid2D<T, number_t, Identifier>& grid)
                                                  {Identifier ident; return ident;},

                                                  [&](Grid2D<T, number_t, Identifier>& grid, const Identifier& id){
                                                    grid.clear();
                                                  }
                                                  );

    if (id_functions_set){
      prev_functions = std::make_tuple(to_id_function, from_id_function);
    }

    id_functions_set = true;

    to_id_function = to_id_f;
    from_id_function = from_id_f;

    return prev_functions;
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  bool Grid2D<T, number_t, Identifier>::inside(const struct pos_t<diff_number_t>& pos) const{

    number_t x = static_cast<number_t>(pos.x);
    number_t y = static_cast<number_t>(pos.y);

    if (y < 0 || x < 0 || y >= height() || x >= width(y)) return false;
    return true;
  }

  template<class T, class number_t, class Identifier>
  bool Grid2D<T, number_t, Identifier>::inside(number_t tile) const {
    return (tile >= 0 && tile < max_tile());
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  number_t Grid2D<T, number_t, Identifier>::as_tile(const struct pos_t<diff_number_t>& pos) const{

    if (!inside<diff_number_t>(pos)){
      throw std::out_of_range("The provided position is not inside the grid!");
    }

    number_t tile = 0;

    for(diff_number_t y = 0; y < pos.y; y++){
      tile += static_cast<diff_number_t>(grid[y].size());
    }

    tile += pos.x;

    return tile;
  }

  template<class T, class number_t, class Identifier>
  struct pos_t<number_t> Grid2D<T, number_t, Identifier>::to_pos(const number_t tile) const{

    if (tile < 0 || tile >= max_tile()){
      throw std::out_of_range("The provided tile is not inside the grid!");
    }

    number_t ctile = tile;
    struct pos_t<number_t> pos {0, 0};

    //grid[0] is guaranteed by tile >= max_tile
    number_t current_row = 0;
    number_t rowsize = grid[current_row].size();
    current_row++;

    while (ctile >= rowsize){
      pos.y++;
      ctile -= rowsize;

      rowsize = grid[current_row].size();
      current_row++;
    }

    pos.x = ctile;

    return pos;
  }

  template<class T, class number_t, class Identifier>
  number_t Grid2D<T, number_t, Identifier>::max_tile() const{

    number_t mtile = 0;

    for(const std::vector<T>& row : grid){
      mtile += static_cast<number_t>(row.size());
    }
    return mtile;
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  number_t Grid2D<T, number_t, Identifier>::move_right(struct pos_t<diff_number_t>& pos, number_t n_tiles) const{

    number_t ctile = as_tile<diff_number_t>(pos);
    struct pos_t<number_t> new_pos = to_pos(ctile + n_tiles);

    pos.x = static_cast<diff_number_t>(new_pos.x);
    pos.y = static_cast<diff_number_t>(new_pos.y);

    return (ctile + n_tiles);
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  number_t Grid2D<T, number_t, Identifier>::move_left(struct pos_t<diff_number_t>& pos, number_t n_tiles) const{

    number_t ctile = as_tile<diff_number_t>(pos);
    struct pos_t<number_t> new_pos = to_pos(ctile - n_tiles);

    pos.x = static_cast<diff_number_t>(new_pos.x);
    pos.y = static_cast<diff_number_t>(new_pos.y);

    return (ctile - n_tiles);
  }

  template<class T, class number_t, class Identifier>
  void Grid2D<T, number_t, Identifier>::clear(){
    grid.clear();
  }

  template<class T, class number_t, class Identifier>
  bool Grid2D<T, number_t, Identifier>::empty() const {
    return (height() == 0);
  }

  template<class T, class number_t, class Identifier>
  number_t Grid2D<T, number_t, Identifier>::replace(const T& replaced_element, const T& new_element, number_t max_replacements){

    number_t n_replaced = 0;

    for (number_t y = 0; y < height(); y++){
      for(number_t x = 0; x < width(y); x++){

        if (n_replaced >= max_replacements) return n_replaced;

        if (grid[y][x] == replaced_element){
          grid[y][x] = new_element;
          n_replaced++;
        }

      }
    }

    return n_replaced;
  }

  template<class T, class number_t, class Identifier>
  number_t Grid2D<T, number_t, Identifier>::replace_all(const T& replaced_element, const T& new_element){

    number_t n_replaced = 0;

    for (number_t y = 0; y < height(); y++){
      for(number_t x = 0; x < width(y); x++){

        if (grid[y][x] == replaced_element){
          grid[y][x] = new_element;
          n_replaced++;
        }

      }
    }

    return n_replaced;
  }

  //access functions

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  const T& Grid2D<T, number_t, Identifier>::at_tile(const diff_number_t tile_number) const{

    struct pos_t<number_t> pos = to_pos(tile_number);
    return grid[pos.y][pos.x];
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  const std::vector<T>& Grid2D<T, number_t, Identifier>::operator[](const diff_number_t idx) const{
    return grid[idx];
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  const T& Grid2D<T, number_t, Identifier>::operator[](const struct pos_t<diff_number_t>& pos) const{
    return grid[pos.y][pos.x];
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  T& Grid2D<T, number_t, Identifier>::at_tile(const diff_number_t tile_number){

    struct pos_t<number_t> pos = to_pos(tile_number);
    return grid[pos.y][pos.x];
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  std::vector<T>& Grid2D<T, number_t, Identifier>::operator[](const diff_number_t idx){
    return grid[idx];
  }

  template<class T, class number_t, class Identifier>
  template<class diff_number_t>
  T& Grid2D<T, number_t, Identifier>::operator[](const struct pos_t<diff_number_t>& pos){
    return grid[pos.y][pos.x];
  }

  //row adding

  template<class T, class number_t, class Identifier>
  Grid2D<T, number_t, Identifier>& Grid2D<T, number_t, Identifier>::operator<<(const std::vector<T>& row){
    grid.push_back(row);
    return (*this);
  }

  template<class T, class number_t, class Identifier>
  Grid2D<T, number_t, Identifier>& Grid2D<T, number_t, Identifier>::operator<<(const std::string& row) requires std::same_as<T, char> {

    std::vector<char> V;
    for(const char& c : row) V.push_back(c);

    grid.push_back(V);
    return (*this);
  }

  //CharGrid2D
  //============
  //============

  template<class number_t>
  std::string CharGrid2D<number_t>::default_to_id(const Grid2D<char, number_t, std::string>& cgrid){

    std::string id;

    for(int y = 0; y < cgrid.height(); y++){
      for(int x = 0; x < cgrid.width(y); x++){
        id += cgrid[y][x];
      }
      id += '\n';
    }

    return id;
  }

  template<class number_t>
  void CharGrid2D<number_t>::default_from_id(Grid2D<char, number_t, std::string>& cgrid, const std::string& id){

    cgrid.clear();

    size_t spos = 0;

    while (true){

      size_t prev_spos = spos;
      spos = id.find('\n', spos);

      if (spos == std::string::npos) break;

      std::vector<char> row;
      for(; prev_spos < spos; prev_spos++){
        row.push_back(id[prev_spos]);
      }

      cgrid << row;
      spos++;
    }

  }

  template<class number_t>
  CharGrid2D<number_t>::CharGrid2D() : Grid2D<char, number_t, std::string>() {
    this->set_id_functions( CharGrid2D<number_t>::default_to_id, CharGrid2D<number_t>::default_from_id );
  }
  template<class number_t>
  CharGrid2D<number_t>::CharGrid2D(const typename Grid2D<char, number_t, std::string>::grid_t& grid) : Grid2D<char, number_t, std::string>(grid) {
    this->set_id_functions( CharGrid2D<number_t>::default_to_id, CharGrid2D<number_t>::default_from_id );
  }
  template<class number_t>
  CharGrid2D<number_t>::CharGrid2D(
                                    const std::function<char(number_t, number_t)>& init_func, const std::vector<number_t>& row_sizes
                                  ) : Grid2D<char, number_t, std::string>(init_func, row_sizes)
                                  {
    this->set_id_functions( CharGrid2D<number_t>::default_to_id, CharGrid2D<number_t>::default_from_id );
  }

  template<class number_t>
  std::tuple<
            typename Grid2D<char, number_t, std::string>::to_id_function_t,
            typename Grid2D<char, number_t, std::string>::from_id_function_t
            >
  CharGrid2D<number_t>::set_id_functions_to_default(){
    return this->set_id_functions( CharGrid2D<number_t>::default_to_id, CharGrid2D<number_t>::default_from_id );
  }

  //struct pos_t

  //general functions

  template<class number_t>
  template<class diff_number_t>
  struct pos_t<diff_number_t> pos_t<number_t>::as_type() const{

    struct pos_t<diff_number_t> new_pos {
                                            static_cast<diff_number_t>(this->x),
                                            static_cast<diff_number_t>(this->y)
                                          };
    return new_pos;
  }

  //comparisons

  template<class number_t>
  bool pos_t<number_t>::operator<(const struct pos_t<number_t>& other) const{

    if (x < other.x) return true;
    else if (x > other.x) return false;

    if (y < other.y) return true;
    else if (y > other.y) return false;

    return false;
  }

  template<class number_t>
  bool pos_t<number_t>::operator<=(const struct pos_t<number_t>& other) const{

    if (*(const_cast<struct pos_t<number_t>*>(this)) == other) return true;
    return (*(const_cast<struct pos_t<number_t>*>(this)) < other);

  }
  template<class number_t>
  bool pos_t<number_t>::operator>(const struct pos_t<number_t>& other) const{
    return (!(*(const_cast<struct pos_t<number_t>*>(this)) <= other));
  }
  template<class number_t>
  bool pos_t<number_t>::operator>=(const struct pos_t<number_t>& other) const{
    return (!(*(const_cast<struct pos_t<number_t>*>(this)) < other));
  }
  template<class number_t>
  bool pos_t<number_t>::operator==(const struct pos_t<number_t>& other) const{
    return (x == other.x && y == other.y);
  }
  template<class number_t>
  bool pos_t<number_t>::operator!=(const struct pos_t<number_t>& other) const{
    return (!(*(const_cast<struct pos_t<number_t>*>(this)) == other));
  }

  //arithmetic

  template<class number_t>
  struct pos_t<number_t> pos_t<number_t>::operator-() const{
    return {-x, -y};
  }

  template<class number_t>
  struct pos_t<number_t> pos_t<number_t>::operator-(const struct pos_t<number_t>& other_pos) const{
    return {x - other_pos.x, y - other_pos.y};
  }

  template<class number_t>
  struct pos_t<number_t>& pos_t<number_t>::operator-=(const struct pos_t<number_t>& other_pos){

    x -= other_pos.x;
    y -= other_pos.y;

    return (*this);
  }

  template<class number_t>
  struct pos_t<number_t> pos_t<number_t>::operator+(const struct pos_t<number_t>& other_pos) const{
    return {x + other_pos.x, y + other_pos.y};
  }

  template<class number_t>
  struct pos_t<number_t>& pos_t<number_t>::operator+=(const struct pos_t<number_t>& other_pos){

    x += other_pos.x;
    y += other_pos.y;

    return (*this);
  }

  //=====================
  // SORTING & INSERTION
  //=====================

  template<class T, class iterator_t>
  iterator_t bisect_left(const iterator_t& begin, const iterator_t& end, const T& val) requires (std::same_as<std::iter_value_t<iterator_t>, T>){
    //returns the iterator position where to insert T, i.e. if it is the result, *(it-1) < T <= *(it)

    std::function<bool(const T&, const T&)> equal = [](const T& a, const T& b){return !((a < b) || (b < a));};
    std::function<bool(const T&, const T&)> leq = [](const T& a, const T& b) {return ((a < b) || !(b < a));};

    iterator_t left = begin;
    iterator_t right = end;

    size_t ldist = 0;
    size_t rdist = std::distance(begin, end);

    while (ldist < rdist){

      size_t mdist = ((rdist - ldist) >> 1);
      iterator_t middle = std::next(left, mdist);

      if (leq(val, (*middle))){
          if ((ldist + mdist) == 0) return middle;
          else if (*(std::prev(middle)) < val) return middle;
      }

      //no insertion point found, continue
      if (leq(val, (*middle))){
        right = middle;
        rdist = ldist + mdist;
      }
      else{
        left = std::next(middle);
        ldist = ldist + mdist + 1;
      }
    }
    //no
    return left;
  }

  template<class T, class iterator_t>
  iterator_t bisect_right(const iterator_t& begin, const iterator_t& end, const T& val) requires (std::same_as<std::iter_value_t<iterator_t>, T>){
    //returns the iterator position one after the insertion pos for T, i.e. if it is the result, *(it-1) <= T < *(it)
    std::function<bool(const T&, const T&)> equal = [](const T& a, const T& b){return !((a < b) || (b < a));};
    std::function<bool(const T&, const T&)> leq = [](const T& a, const T& b) {return ((a < b) || !(b < a));};

    iterator_t left = begin;
    iterator_t right = end;

    size_t ldist = 0;
    size_t rdist = std::distance(begin, end);

    while (ldist < rdist){

      size_t mdist = ((rdist - ldist) >> 1);
      iterator_t middle = std::next(left, mdist);

      if (val < (*middle)){
          if ((ldist + mdist) == 0) return middle;
          else if (leq(*(std::prev(middle)), val)) return middle;
      }

      //no insertion point found, continue
      if (val < (*middle)){
        right = middle;
        rdist = ldist + mdist;
      }
      else{
        left = std::next(middle);
        ldist = ldist + mdist + 1;
      }
    }
    //no
    return left;
  }

  template<InsertContainer container_t>
  typename container_t::iterator insert_sorted(container_t& container, const typename container_t::value_type& val){

    typename container_t::iterator insert_position = bisect_left(container.begin(), container.end(), val);
    container.insert(insert_position, val);


    return insert_position;
  }

  std::string __int128_to_string(__int128 value) {

      if (value == 0) {
          return "0";
      }

      bool negative = value < 0;

      unsigned __int128 n = negative
          ? -(value + 1) + 1
          : value;

      std::string result;

      while (n > 0) {
          result += '0' + static_cast<int>(n % 10);
          n /= 10;
      }

      if (negative) {
          result += '-';
      }

      std::reverse(result.begin(), result.end());
      return result;
  }

  template<class number_t>
  number_t manhattan(const struct pos_t<number_t>& p1, const struct pos_t<number_t>& p2){
    return (std::abs(p1.x - p2.x) + std::abs(p1.y - p2.y));
  }


  template<class number_t, class Identifier>
  std::string to_string(const Grid2D<char, number_t, Identifier>& g2d){

    std::string grid_string;

    for (number_t y = 0; y < g2d.height(); y++){
      for(number_t x = 0; x < g2d.width(y); x++){
        grid_string += g2d[y][x];
      }
      grid_string += "\n";
    }
    return grid_string;
  }

  template<class any_number_t, class number_t, class Identifier>
  std::string to_string(const Grid2D<any_number_t, number_t, Identifier>& g2d){

    std::string grid_string;

    for (number_t y = 0; y < g2d.height(); y++){
      for(number_t x = 0; x < g2d.width(y); x++){
        grid_string += std::to_string(g2d[y][x]);
      }
      grid_string += "\n";
    }
    return grid_string;
  }

  template<class number_t>
  std::string to_string(const struct pos_t<number_t>& pos){

    std::string back = "(x: " + std::to_string(pos.x) + ", y: " + std::to_string(pos.y) + ")";
    return back;
  }

  std::string to_string(__int128 value){
    return __int128_to_string(value);
  }

  size_t combine_hash(const size_t& h1, const size_t& h2){

    size_t seed = h1;
    seed ^= h2 + 0x9e3779b9 + (seed<<6) + (seed>>2);
    return seed;
  }

  template<class iterator_t>
  std::string to_string(
                        const iterator_t& begin,
                        const iterator_t& end,
                        const std::function<std::string(const std::iter_value_t<iterator_t>&)>& as_string
                      ){
      std::string s;
      iterator_t it = begin;

      while (it != end){
        s += as_string((*it));

        it = std::next(it);
      }

      return s;
  }

  template<IsContainer<> container_t>
  std::string to_string(
                        const container_t& container,
                        const std::function<std::string(const typename container_t::value_type&)>& as_string
                      ){

      return to_string(container.begin(), container.end(), as_string);
  }

}


template<>
template<class number_t>
struct std::hash<struct aoc::pos_t<number_t>>{

  size_t operator()(const struct aoc::pos_t<number_t>& pos) const {

    size_t x_seed, y_seed;

    x_seed = std::hash<number_t>()(pos.x);
    y_seed = std::hash<number_t>()(pos.y);

    return aoc::combine_hash(x_seed, y_seed);
  }

};

template<class number_t>
std::ostream& operator<<(std::ostream& cout, const struct aoc::pos_t<number_t>& pos){

  cout << aoc::to_string(pos);

  return cout;
}

template<class T, class number_t, class Identifier>
std::ostream& operator<<(std::ostream& cout, const aoc::Grid2D<T, number_t, Identifier>& grid){

  cout << aoc::to_string(grid);
  return cout;
}

template<class number_t>
std::ostream& operator<<(std::ostream& cout, const aoc::CharGrid2D<number_t>& cgrid){

  cout << static_cast<const aoc::Grid2D<char, number_t, std::string>&>(cgrid);

  return cout;
}
