#include <iostream>
#include <deque>
#include <vector>

#include "../aoc_std.h"

using aoc::Grid2D;
using aoc::pos_t;
using aoc::MinHeap;


void get_input(std::vector<Grid2D<char>>&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << std::to_string(solve()) << "\n";

  return 0;
}

void get_input(std::vector<Grid2D<char>>& grids){

  Grid2D<char> current_grid;

  std::string line;

  while (std::getline(std::cin, line)) {

    if (line.empty()){
      grids.push_back(current_grid);
      current_grid.clear();
    }
    else{
      current_grid << line;
    }

  }

  grids.push_back(current_grid);

}

__int128 solve(){

  std::vector<Grid2D<char>> grids;

  get_input(grids);

  return 0;
}
