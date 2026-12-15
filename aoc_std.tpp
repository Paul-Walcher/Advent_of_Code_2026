
namespace aoc{

  //GRID

  template<class T, class number_t>
  Grid2D<T, number_t>::Grid2D(){
    this->create_id_function =    [](const Grid2D<T, number_t>& g2d)
                                  {
                                    return Grid2D<T, number_t>::standard_id_function(g2d);
                                  };
  }

  template<class T, class number_t>
  Grid2D<T, number_t>::Grid2D(const grid_t& init_grid){

    this->grid = init_grid;

    this->create_id_function =    [](const Grid2D<T, number_t>& g2d)
                                  {
                                    return Grid2D<T, number_t>::standard_id_function(g2d);
                                  };

  }

  template<class T, class number_t>
  Grid2D<T, number_t>::Grid2D(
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

        this->create_id_function =    [=](const Grid2D<T, number_t>& g2d)
                                      {
                                        return func(g2d);
                                      };

  }

  //identifier function

  template<class T, class number_t>
  typename Grid2D<T, number_t>::identifier_t Grid2D<T, number_t>::standard_id_function(const Grid2D<char, number_t>& grid2d){

    std::string back;

    for(const std::vector<char>& row : grid2d.grid){
      for(const char& c : row){
        back += c;
      }
    }

    return back;
  }

  template<class T, class number_t>
  template<class X>
  typename Grid2D<T, number_t>::identifier_t Grid2D<T, number_t>::standard_id_function(const Grid2D<X, number_t>& grid2d){

    std::string back;

    for(const std::vector<X>& row : grid2d.grid){
      for(const X& n : row){
        back += std::to_string(n);
      }
    }

    return back;
  }

  //general functions
  template<class T, class number_t>
  number_t Grid2D<T, number_t>::height() const {
    return static_cast<number_t>(this->grid.size());
  }

  template<class T, class number_t>
  number_t Grid2D<T, number_t>::width(const number_t row_index) const {
    return static_cast<number_t>(this->grid[row_index].size());
  }

  template<class T, class number_t>
  typename Grid2D<T, number_t>::identifier_t Grid2D<T, number_t>::id() const{
    return Grid2D<T, number_t>::create_id_function((*this));
  }

  template<class T, class number_t>
  template<class diff_number_t>
  bool Grid2D<T, number_t>::inside(const struct pos_t<diff_number_t>& pos) const{

    number_t x = static_cast<number_t>(pos.x);
    number_t y = static_cast<number_t>(pos.y);

    if (y < 0 || x < 0 || y >= height() || x >= width(y)) return false;
    return true;
  }

  template<class T, class number_t>
  bool Grid2D<T, number_t>::inside(number_t tile) const {
    return (tile >= 0 && tile < max_tile());
  }

  template<class T, class number_t>
  template<class diff_number_t>
  number_t Grid2D<T, number_t>::as_tile(const struct pos_t<diff_number_t>& pos) const{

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

  template<class T, class number_t>
  struct pos_t<number_t> Grid2D<T, number_t>::to_pos(const number_t tile) const{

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

  template<class T, class number_t>
  number_t Grid2D<T, number_t>::max_tile() const{

    number_t mtile = 0;

    for(const std::vector<T>& row : grid){
      mtile += static_cast<number_t>(row.size());
    }
    return mtile;
  }

  template<class T, class number_t>
  template<class diff_number_t>
  number_t Grid2D<T, number_t>::move_right(struct pos_t<diff_number_t>& pos, number_t n_tiles) const{

    number_t ctile = as_tile<diff_number_t>(pos);
    struct pos_t<number_t> new_pos = to_pos(ctile + n_tiles);

    pos.x = static_cast<diff_number_t>(new_pos.x);
    pos.y = static_cast<diff_number_t>(new_pos.y);

    return (ctile + n_tiles);
  }

  template<class T, class number_t>
  template<class diff_number_t>
  number_t Grid2D<T, number_t>::move_left(struct pos_t<diff_number_t>& pos, number_t n_tiles) const{

    number_t ctile = as_tile<diff_number_t>(pos);
    struct pos_t<number_t> new_pos = to_pos(ctile - n_tiles);

    pos.x = static_cast<diff_number_t>(new_pos.x);
    pos.y = static_cast<diff_number_t>(new_pos.y);

    return (ctile - n_tiles);
  }

  template<class T, class number_t>
  void Grid2D<T, number_t>::clear(){
    grid.clear();
  }

  template<class T, class number_t>
  bool Grid2D<T, number_t>::empty() const {
    return (height() == 0);
  }

  //access functions

  template<class T, class number_t>
  template<class diff_number_t>
  const T& Grid2D<T, number_t>::at_tile(const diff_number_t tile_number) const{

    struct pos_t<number_t> pos = to_pos(tile_number);
    return grid[pos.y][pos.x];
  }

  template<class T, class number_t>
  template<class diff_number_t>
  const std::vector<T>& Grid2D<T, number_t>::operator[](const diff_number_t idx) const{
    return grid[idx];
  }

  template<class T, class number_t>
  template<class diff_number_t>
  const T& Grid2D<T, number_t>::operator[](const struct pos_t<diff_number_t>& pos) const{
    return grid[pos.y][pos.x];
  }

  template<class T, class number_t>
  template<class diff_number_t>
  T& Grid2D<T, number_t>::at_tile(const diff_number_t tile_number){

    struct pos_t<number_t> pos = to_pos(tile_number);
    return grid[pos.y][pos.x];
  }

  template<class T, class number_t>
  template<class diff_number_t>
  std::vector<T>& Grid2D<T, number_t>::operator[](const diff_number_t idx){
    return grid[idx];
  }

  template<class T, class number_t>
  template<class diff_number_t>
  T& Grid2D<T, number_t>::operator[](const struct pos_t<diff_number_t>& pos){
    return grid[pos.y][pos.x];
  }

  //row adding

  template<class T, class number_t>
  Grid2D<T, number_t>& Grid2D<T, number_t>::operator<<(const std::vector<T>& row){
    grid.push_back(row);
    return (*this);
  }

  template<class T, class number_t>
  Grid2D<T, number_t>& Grid2D<T, number_t>::operator<<(const std::string& row) requires std::same_as<T, char> {

    std::vector<char> V;
    for(const char& c : row) V.push_back(c);

    grid.push_back(V);
    return (*this);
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


  template<class number_t>
  std::string to_string(const Grid2D<char, number_t>& g2d){

    std::string grid_string;

    for (number_t y = 0; y < g2d.height(); y++){
      for(number_t x = 0; x < g2d.width(y); x++){
        grid_string += g2d[y][x];
      }
      grid_string += "\n";
    }
    return grid_string;
  }

  template<class any_number_t, class number_t>
  std::string to_string(const Grid2D<any_number_t, number_t>& g2d){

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

template<class T, class number_t>
std::ostream& operator<<(std::ostream& cout, const aoc::Grid2D<T, number_t>& grid){

  cout << aoc::to_string(grid);
  return cout;
}
