#include <iostream>
#include <deque>
#include <vector>
#include <limits>
#include <tuple>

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

void get_input(std::vector<Grid2D<char>>&);

std::tuple<__int128, struct pos_t<distance_t>> min_way_for_robot(Graph<struct pos_t<distance_t>>&, const std::vector<struct pos_t<distance_t>>&);
//returns the minimum way for any one robot. Gives back (min_way, robot_pos)

__int128 move_robots_to_shelter(const Grid2D<char>&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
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

std::tuple<__int128, struct pos_t<distance_t>> min_way_for_robot(
                                                                  Graph<struct pos_t<distance_t>>& graph,
                                                                  const std::vector<struct pos_t<distance_t>>& robots
                                                                ){

  __int128 min_way = std::numeric_limits<__int128>::max();
  struct pos_t<distance_t> min_robot {0, 0};


  return std::make_tuple(min_way, min_robot);
}

__int128 move_robots_to_shelter(const Grid2D<char>& given_grid){

  Grid2D<char> grid(given_grid);
  __int128 min_paths_length = 0;

  std::vector<struct pos_t<distance_t>> robot_positions;

  std::vector<struct pos_t<distance_t>> offsets = {
                                                      {-1, 0},
                                                      {0, 1},
                                                      {1, 0},
                                                      {0, -1}
                                                    };

  Graph<struct pos_t<distance_t>, distance_t> G;

  //constructing graph
  for(int y = 0; y < grid.height(); y++){
    for(int x = 0; x < grid.width(y); x++){

        struct pos_t<distance_t> pos{x, y};
        if (grid[pos] != BARRIER){

          G.create_node(pos);

        }

        if (grid[pos] == ROBOT) robot_positions.push_back(pos);

    }
  }

  for(int y = 0; y < grid.height(); y++){
    for(int x = 0; x < grid.width(y); x++){

        struct pos_t<distance_t> pos{x, y};
        if (grid[pos] != BARRIER){

          for(const struct pos_t<distance_t>& off : offsets){

            struct pos_t<distance_t> new_pos = pos + off;

            if (grid.inside(new_pos) && grid[new_pos] != BARRIER){

              G.add_directed_edge(pos, new_pos, 1);

            }

          }

        }

    }
  }



  return 1;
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
