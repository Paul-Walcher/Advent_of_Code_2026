/*
Header for aoc standard functions.
*/

#include <string>
#include <algorithm>
#include <vector>
#include <functional>
#include <stdexcept>

namespace aoc{

  template<class number_t>
  struct pos_t;

  template<class T, class number_t = long long int>
  class Grid2D{

    public:

      typedef number_t coord_t;
      typedef std::string identifier_t;
      typedef std::vector<std::vector<T>> grid_t;

    protected:

      std::function<identifier_t(const Grid2D<T, number_t>&)> create_id_function;

    public:

      grid_t grid;

      Grid2D();
      Grid2D(const grid_t&);
      Grid2D(const std::function<T(number_t, number_t)>&, const std::vector<number_t>&);

      //general functions

      number_t height() const;
      number_t width(const number_t) const;
      //returns the width of the row of the given number

      static identifier_t standard_id_function(const Grid2D<char, number_t>&);
      static identifier_t standard_id_function(const Grid2D<T, number_t>&);
      //standard id function for char
      //standard id function for numeric content
      identifier_t id() const;

      template<class diff_number_t>
      bool inside(const struct pos_t<diff_number_t>&) const;
      //if the position is inside the grid
      bool inside(const number_t) const;
      //if the tile is inside the grid

      template<class diff_number_t>
      number_t as_tile(const struct pos_t<diff_number_t>&) const;
      //transforms a position into a tile
      struct pos_t<number_t> to_pos(const number_t) const;
      //transforms a tile into a position
      number_t max_tile() const;
      //the maximum value for a tile
      template<class diff_number_t>
      number_t move_right(struct pos_t<diff_number_t>&, number_t) const;
      //moves the tile right by the given number.
      //right on the current row, if it reaches the end it goes to the next line
      //Modifies the given position, and returns the new tile it lands on
      //If the position that was reached is invalid, an error is raised
      template<class diff_number_t>
      number_t move_left(struct pos_t<diff_number_t>&, number_t) const;
      //moves the tile left by the given number.
      //right on the current row, if it reaches the end it goes to the next line
      //Modifies the given position, and returns the new tile it lands on
      //If the position that was reached is invalid, an error is raised


      //access operators

      template<class diff_number_t>
      T& at_tile(const diff_number_t);

      template<class diff_number_t>
      std::vector<T>& operator[](const diff_number_t);

      template<class diff_number_t>
      T& operator[](const struct pos_t<diff_number_t>&);


  };

  template<class number_t = long long int>
  struct pos_t{

    number_t x = 0;
    number_t y = 0;

    //general functions

    template<class diff_number_t>
    struct pos_t<diff_number_t> as_type() const;

    //comparisons

    bool operator<(const struct pos_t<number_t>&) const;
    bool operator<=(const struct pos_t<number_t>&) const;
    bool operator>(const struct pos_t<number_t>&) const;
    bool operator>=(const struct pos_t<number_t>&) const;
    bool operator==(const struct pos_t<number_t>&) const;
    bool operator!=(const struct pos_t<number_t>&) const;

    //arithmetic

    struct pos_t<number_t> operator-() const;
    struct pos_t<number_t> operator-(const struct pos_t<number_t>&) const;
    struct pos_t<number_t>& operator-=(const struct pos_t<number_t>&);
    struct pos_t<number_t> operator+(const struct pos_t<number_t>&) const;
    struct pos_t<number_t>& operator+=(const struct pos_t<number_t>&);

  };

  std::string __int128_to_string(__int128 value);
}

namespace std{

  template<class number_t>
  std::string to_string(const aoc::Grid2D<char, number_t>&);

  template<class any_number_t, class number_t>
  std::string to_string(const aoc::Grid2D<any_number_t, number_t>&);


  template<class number_t>
  std::string to_string(const struct aoc::pos_t<number_t>&);

  std::string to_string(__int128 value);

}
