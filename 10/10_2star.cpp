#include <iostream>
#include <deque>
#include <vector>
#include <limits>
#include <tuple>
#include <unordered_map>

#include "../aoc_std.h"

using aoc::Grid2D;
using aoc::pos_t;
using aoc::MinHeap;
using aoc::Graph;

using distance_t = long long int;

template<class T>
using node_t = typename Graph<T, distance_t>::node_t;

const char BARRIER = '#';
const char TILE = '.';
const char ROBOT = '@';
const char SHELTER = 'S';

enum direction_t{

  LEFT,
  RIGHT,
  UP,
  DOWN

};

const std::unordered_map<enum direction_t, const struct pos_t<distance_t>> direction_to_offset
= {
    {direction_t::LEFT, {-1, 0}},
    {direction_t::RIGHT, {1, 0}},
    {direction_t::UP, {0, -1}},
    {direction_t::DOWN, {0, 1}}
  };


__int128 move_robots_to_shelter(const Grid2D<char>&);
void get_input(std::vector<Grid2D<char>>&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
}

__int128 move_robots_to_shelter(const Grid2D<char>& given_grid){

  __int128 min_paths_length = 0;



  return min_paths_length;
}

void get_input(std::vector<Grid2D<char>>& grids){

  grids.clear();

  Grid2D<char> cgrid;
  std::string line;

  while (std::getline(std::cin, line)){

    if (line.empty()){

      grids.push_back(cgrid);
      cgrid.clear();

    }
    else{
      cgrid << line;
    }

  }

  if (!cgrid.empty()) grids.push_back(cgrid);

}

__int128 solve(){

  std::vector<Grid2D<char>> grids;

  get_input(grids);

  __int128 min_paths = 1;

  for (const Grid2D<char>& grid : grids){

    min_paths *= (move_robots_to_shelter(grid));

  }

  return min_paths;
}
