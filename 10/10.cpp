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

std::tuple<__int128, struct pos_t<distance_t>, struct pos_t<distance_t>>
                                                                  min_way_for_robot(
                                                                  Graph<struct pos_t<distance_t>>&,
                                                                  const std::vector<struct pos_t<distance_t>>&,
                                                                  const std::vector<struct pos_t<distance_t>>&
                                                                );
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

std::tuple<__int128, struct pos_t<distance_t>, struct pos_t<distance_t>>
                                                                  min_way_for_robot(
                                                                  Graph<struct pos_t<distance_t>>& graph,
                                                                  const std::vector<struct pos_t<distance_t>>& robots,
                                                                  const std::vector<struct pos_t<distance_t>>& shelters
                                                                ){

  __int128 min_way = std::numeric_limits<__int128>::max();
  struct pos_t<distance_t> min_robot {0, 0};
  struct pos_t<distance_t> min_shelter {0, 0};

  std::function<
                distance_t(
                  const Graph<struct pos_t<distance_t>, distance_t>::const_node_ptr_t&,
                  const Graph<struct pos_t<distance_t>, distance_t>::const_node_ptr_t&)>
  heuristic = [](
                  const Graph<struct pos_t<distance_t>, distance_t>::const_node_ptr_t& current_node,
                  const Graph<struct pos_t<distance_t>, distance_t>::const_node_ptr_t& end_node
                  ){

                    return aoc::manhattan(current_node->id, end_node->id);
                  };

  std::vector<struct pos_t<distance_t>> remaining_shelters = shelters;

  for (const struct pos_t<distance_t>& robot : robots){

    std::vector<
                std::tuple<
                            typename Graph<struct pos_t<distance_t>, distance_t>::node_ptr_t,
                            typename Graph<struct pos_t<distance_t>, distance_t>::node_ptr_t,
                            distance_t
                          >
                > removed_edges, temp_removed_edges;

    std::vector<struct pos_t<distance_t>> removed_nodes;
    //removing all other robot connectionsd
    for (const struct pos_t<distance_t>& robot_obstacle : robots){

      if (robot_obstacle == robot) continue;

      removed_nodes.push_back(robot_obstacle);
      temp_removed_edges = graph.remove_node(robot_obstacle);

      removed_edges.insert(removed_edges.end(), temp_removed_edges.begin(), temp_removed_edges.end());

    }

    //doing astar
    typename Graph<struct pos_t<distance_t>, distance_t>::A_STAR a_star(heuristic);

    for (const struct pos_t<distance_t>& shelter : remaining_shelters){
        std::tuple<distance_t, std::vector<struct pos_t<distance_t>>> dist_path = a_star(graph.get_node(robot), graph.get_node(shelter));

        distance_t dist = std::get<0>(dist_path);

        if (dist < min_way){
          min_way = dist;
          min_robot = robot;
          min_shelter = shelter;
        }
    }

    //adding the robot connections back

    for(const auto& nid : removed_nodes){
      graph.create_node(nid);
    }

    for(const auto& edge : removed_edges){
      graph.add_directed_edge(std::get<0>(edge)->id, std::get<1>(edge)->id, std::get<2>(edge));
    }

  }


  return std::make_tuple(min_way, min_robot, min_shelter);
}

__int128 move_robots_to_shelter(const Grid2D<char>& given_grid){

  Grid2D<char> grid(given_grid);
  __int128 min_paths_length = 0;

  std::vector<struct pos_t<distance_t>> robot_positions, shelter_positions;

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
        if (grid[pos] == SHELTER) shelter_positions.push_back(pos);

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

  Grid2D<char>& g1 = grid;

  int robots = robot_positions.size();
  for(int i = 0; i < robots; i++){

    auto ret = min_way_for_robot(G, robot_positions, shelter_positions);

    robot_positions.erase(std::find(robot_positions.begin(), robot_positions.end(), std::get<1>(ret)));
    shelter_positions.erase(std::find(shelter_positions.begin(), shelter_positions.end(), std::get<2>(ret)));

    min_paths_length += std::get<0>(ret);
  }

  return min_paths_length;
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
