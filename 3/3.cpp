#include <iostream>
#include <vector>
#include <string>

const char TREE = '#';
const char EMPTY = '.';

typedef unsigned long long ull;
typedef std::vector<std::string> grid_t;

struct point{
    int x = 0;
    int y = 0;
};

bool inside(int x, int y, int w, int h);
int gwidth(const grid_t& grid);
int gheight(const grid_t& grid);
ull top_left_of_n_squares(const grid_t& grid, const struct point& p);
ull top_left_of_n_squares_rotated(const grid_t& grid, const struct point& p);
void get_grid(grid_t& grid);
ull solve();
ull solve2();

int main(int argc, char** argv){

  ull n_squares = solve2();

  std::cout << n_squares << "\n";

  return 0;
}

bool inside(int x, int y, int w, int h){
  return (x >= 0 && x < w && y >= 0 && y < h);
}

int gwidth(const grid_t& grid){
  if (grid.size() > 0){
    return grid[0].size();
  }
  else{
    return -1;
  }
}

int gheight(const grid_t& grid){
  return grid.size();
}

ull top_left_of_n_squares(const grid_t& grid, const struct point& p){

  int w = gwidth(grid);
  int h = gheight(grid);

  ull squares_found = 0ULL;

  char tl = grid[p.y][p.x];

  if (tl != TREE) return 0ULL;

  if (!inside(p.x, p.y, w, h)) return 0ULL;

  for (int span = 1; (p.x + span) < w; span++){

    //checking
    if (
          !inside(p.x + span, p.y, w, h)
          || !inside(p.x, p.y + span, w, h)
          || !inside(p.x + span, p.y + span, w, h)
        ){
      continue;
    }

    char tr, bl, br;
    tr = grid[p.y][p.x + span];
    bl = grid[p.y + span][p.x];
    br = grid[p.y + span][p.x + span];

    if (tr == TREE && bl == TREE && br == TREE){
      squares_found += 1ULL;
    }

  }

  return squares_found;
}

ull top_left_of_n_squares_rotated(const grid_t& grid, const struct point& p){

  int w = gwidth(grid);
  int h = gheight(grid);

  ull squares_found = 0ULL;

  char tl = grid[p.y][p.x];

  if (tl != TREE) return 0ULL;

  if (!inside(p.x, p.y, w, h)) return 0ULL;

  for (int xspan = 1; (p.x + xspan) < w; xspan++){
    for(int yspan = 0; (p.y + yspan) < h; yspan++){

      struct point trp{p.x + xspan, p.y + yspan};
      struct point brp{trp.x - yspan, trp.y + xspan};
      struct point blp{brp.x - xspan, brp.y - yspan};
      //checking
      if (
            !inside(trp.x, trp.y, w, h)
            || !inside(brp.x, brp.y, w, h)
            || !inside(blp.x, blp.y, w, h)
          ){
        continue;
      }

      char tr, bl, br;
      tr = grid[trp.y][trp.x];
      bl = grid[blp.y][blp.x];
      br = grid[brp.y][brp.x];

      if (tr == TREE && bl == TREE && br == TREE){
        squares_found += 1ULL;
      }
    }
  }

  return squares_found;
}

void get_grid(grid_t& grid){

  for(std::string line; std::getline(std::cin, line);){
    grid.push_back(line);
  }

}

ull solve(){

  grid_t grid;
  get_grid(grid);

  int w = gwidth(grid);
  int h = gheight(grid);

  ull squares = 0ULL;

  for(int y = 0; y < h; y++){
    for (int x = 0; x < w; x++){

      struct point p;
      p.x = x;
      p.y = y;

      squares += top_left_of_n_squares(grid, p);

    }
  }

  return squares;
}

ull solve2(){

  grid_t grid;
  get_grid(grid);

  int w = gwidth(grid);
  int h = gheight(grid);

  ull squares = 0ULL;

  for(int y = 0; y < h; y++){
    for (int x = 0; x < w; x++){

      struct point p;
      p.x = x;
      p.y = y;

      squares += top_left_of_n_squares_rotated(grid, p);

    }
  }

  return squares;
}
