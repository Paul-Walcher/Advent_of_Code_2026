#include <iostream>
#include <deque>
#include <vector>
#include <limits>
#include <algorithm>
#include <tuple>
#include <unordered_map>

#include "../aoc_std.h"

using aoc::Grid2D;
using aoc::CharGrid2D;
using aoc::pos_t;
using aoc::MinHeap;
using aoc::Graph;

using distance_t = long long int;

using CGrid = CharGrid2D<distance_t>;
using coord_t = struct pos_t<distance_t>;
using CGraph = Graph<coord_t, distance_t>;
using edge_t = typename CGraph::edge_t;

const char BARRIER = '#';
const char TILE = '.';
const char ROBOT = '@';
const char SHELTER = 'S';

enum direction_t{

  LEFT,
  RIGHT,
  UP,
  DOWN,
  NONE

};

const std::unordered_map<enum direction_t, enum direction_t> opposite_directions =
        {
          {direction_t::LEFT, direction_t::RIGHT},
          {direction_t::RIGHT, direction_t::LEFT},
          {direction_t::UP, direction_t::DOWN},
          {direction_t::DOWN, direction_t::UP},
          {direction_t::NONE, direction_t::NONE}
        };

struct path_wrapper_t{

  static const distance_t distance_shortened_weight = 1;

  std::string grid_id;
  CGraph* graph = nullptr;
  CGrid* grid = nullptr;
  std::vector<coord_t> robot_positions;
  std::vector<coord_t> shelter_positions;

  distance_t n_instructions = 0;
  distance_t heuristic_value = 0;

  distance_t prev_summed_distances = 0;
  distance_t summed_distances = 0;

  distance_t distance_shortened() const {
    return (summed_distances - prev_summed_distances);
  }

  distance_t distance_shortened_weighted() const {
    return (distance_shortened() * path_wrapper_t::distance_shortened_weight);
  }

  bool operator<(const struct path_wrapper_t& other) const {
    //if (distance_shortened() != other.distance_shortened())
    //  return ((n_instructions + distance_shortened()) < (other.n_instructions + other.distance_shortened()));
    return (
              (n_instructions + heuristic_value)
              <
              (other.n_instructions + other.heuristic_value)
            );
  }

};

template<>
struct std::hash<struct path_wrapper_t>{

  size_t operator()(const struct path_wrapper_t& pw){
    return (hash<std::string>()(pw.grid_id));
  }

};

using PathMinHeap = MinHeap<struct path_wrapper_t>;


const std::unordered_map<enum direction_t, const coord_t> direction_to_offset
= {
    {direction_t::LEFT, {-1, 0}},
    {direction_t::RIGHT, {1, 0}},
    {direction_t::UP, {0, -1}},
    {direction_t::DOWN, {0, 1}}
  };


__int128 move_robots_to_shelter(const CGrid&);
void get_input(std::vector<CGrid>&);
void create_graph(CGraph&, std::vector<coord_t>&, std::vector<coord_t>&, const CGrid&);


__int128 get_min_signals(CGraph&, CGrid&, std::vector<coord_t>&, std::vector<coord_t>&);

std::tuple<distance_t, distance_t> distance_heuristic(CGraph&, const std::vector<coord_t>&, const std::vector<coord_t>&);
void get_next_nodes(const struct path_wrapper_t&, PathMinHeap&);

void remove_other_robot_connections(const coord_t&, const std::vector<coord_t>&, CGraph*, std::vector<edge_t>&);
void add_other_robot_connections_back(CGraph*, std::vector<edge_t>&, const coord_t&, const std::vector<coord_t>&);

std::string get_id(const std::vector<coord_t>&);

bool all_robots_in_different_shelters(const std::vector<coord_t>&, const std::vector<coord_t>&);

bool path_heap_cmp(const struct path_wrapper_t&, const struct path_wrapper_t&);

distance_t manhattan_heuristic(const typename CGraph::const_node_ptr_t& a, const typename CGraph::const_node_ptr_t& b){
  return aoc::manhattan(a->id, b->id);
}

__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
}

__int128 move_robots_to_shelter(const CGrid& grid){

  __int128 min_paths_length = 0;

  CGraph graph;
  std::vector<coord_t> robot_positions, shelter_positions;

  create_graph(graph, robot_positions, shelter_positions, grid);

  CGrid no_robots_grid(grid);
  no_robots_grid.replace_all(ROBOT, TILE);

  min_paths_length = get_min_signals(graph, no_robots_grid, robot_positions, shelter_positions);

  return min_paths_length;
}

bool path_heap_cmp(const struct path_wrapper_t& p1, const struct path_wrapper_t& p2){
  return ((p1.n_instructions + p1.heuristic_value) < (p2.n_instructions + p2.heuristic_value));
}

void create_graph(CGraph& graph, std::vector<coord_t>& robot_positions, std::vector<coord_t>& shelter_positions, const CGrid& grid){

  graph.clear();
  robot_positions.clear();
  shelter_positions.clear();

  for(distance_t y = 0; y < grid.height(); y++){
    for(distance_t x = 0; x < grid.width(y); x++){

      coord_t pos {x, y};
      char tile = grid[pos];

      if (tile == BARRIER) continue;
      if (tile == ROBOT) robot_positions.push_back(pos);
      if (tile == SHELTER) shelter_positions.push_back(pos);

      graph.create_node(pos);

    }
  }

  for(distance_t y = 0; y < grid.height(); y++){
    for(distance_t x = 0; x < grid.width(y); x++){

      coord_t pos {x, y};
      char ctile = grid[pos];

      if (ctile == BARRIER) continue;

      for (const auto& dir_and_offset : direction_to_offset){

        coord_t new_pos = pos + dir_and_offset.second;

        if (!grid.inside(new_pos)) continue;

        char tile = grid[new_pos];

        if (tile == BARRIER) continue;

        graph.add_directed_edge(pos, new_pos, 1);

      }

    }
  }

}

void get_input(std::vector<CGrid>& grids){

  grids.clear();

  CGrid cgrid;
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

std::string get_id(const std::vector<coord_t>& robots){

  std::string ids;

  std::vector<coord_t> rcp = robots;
  std::sort(rcp.begin(), rcp.end());

  for (const coord_t& c : rcp){
    ids += aoc::to_string(c);
  }

  return ids;
}

bool all_robots_in_different_shelters(const std::vector<coord_t>& robots, const std::vector<coord_t>& shelters){

  std::vector<coord_t> sorted_robots, sorted_shelters;

  sorted_robots = robots;
  sorted_shelters = shelters;

  std::sort(sorted_robots.begin(), sorted_robots.end());
  std::sort(sorted_shelters.begin(), sorted_shelters.end());

  for(int i = 0; i < sorted_robots.size(); i++){
    if (sorted_robots[i] != sorted_shelters[i]) return false;
  }

  return true;
}

void get_next_nodes(const struct path_wrapper_t& path_wrapper, PathMinHeap& pheap){

  for(const auto& dir_and_offset : direction_to_offset){

    const coord_t& offset = dir_and_offset.second;

    std::vector<coord_t> new_robot_positions;
    std::unordered_set<coord_t> stationed_robots;
    bool robots_overlapped = false;

    for (const coord_t& robot : path_wrapper.robot_positions){

      coord_t new_coord = robot + offset;

      if (!path_wrapper.grid->inside(new_coord) || (*path_wrapper.grid)[new_coord] == BARRIER){
        if (stationed_robots.contains(robot)){
          robots_overlapped = true;
          break;
        }
        new_robot_positions.push_back(robot);
        stationed_robots.insert(robot);
      }
      else {
        if (stationed_robots.contains(new_coord)){
          robots_overlapped = true;
          break;
        }
        new_robot_positions.push_back(new_coord);
        stationed_robots.insert(new_coord);
      }

    }//end of creating new robot positions

    if (robots_overlapped) continue;

    std::tuple<distance_t, distance_t> H = distance_heuristic((*path_wrapper.graph), new_robot_positions, path_wrapper.shelter_positions);

    distance_t max_dist = std::get<0>(H);
    distance_t dist_sum = std::get<1>(H);

    struct path_wrapper_t new_node {
                                      get_id(new_robot_positions),
                                      path_wrapper.graph,
                                      path_wrapper.grid,
                                      new_robot_positions,
                                      path_wrapper.shelter_positions,
                                      path_wrapper.n_instructions + 1,
                                      max_dist,
                                      path_wrapper.summed_distances,
                                      dist_sum

                                    };

    pheap.insert(new_node);
  }
}

__int128 get_min_signals(CGraph& graph, CGrid& grid, std::vector<coord_t>& robot_positions, std::vector<coord_t>& shelter_positions){

  PathMinHeap pheap;

  __int128 minpath = std::numeric_limits<__int128>::max();

  std::tuple<distance_t, distance_t> H = distance_heuristic(graph, robot_positions, shelter_positions);

  distance_t max_dist = std::get<0>(H);
  distance_t dist_sum = std::get<1>(H);

  struct path_wrapper_t start_node {
                                        get_id(robot_positions),
                                        &graph,
                                        &grid,
                                        robot_positions,
                                        shelter_positions,
                                        0,
                                        max_dist,

                                        std::numeric_limits<distance_t>::max(),
                                        dist_sum
                                        };

  std::unordered_map<std::string, struct path_wrapper_t> visited_nodes;

  pheap.insert(start_node);

  while (pheap.size() > 0){

    struct path_wrapper_t node = pheap.pop();

    //checking the finish condition
    if (all_robots_in_different_shelters(node.robot_positions, node.shelter_positions)) {

      return (node.n_instructions);

    }

    if (visited_nodes.contains(node.grid_id)){

      struct path_wrapper_t known_node = visited_nodes[node.grid_id];

      if (node.n_instructions < known_node.n_instructions){

        visited_nodes.erase(visited_nodes.find(known_node.grid_id));
        pheap.insert(node);

      }

      continue;
    }

    visited_nodes[node.grid_id] = node;

    //otherwise create new nodes, and continue
    get_next_nodes(node, pheap);

  }

  return minpath;
}

void remove_other_robot_connections(const coord_t& keep_robot, const std::vector<coord_t>& all_robots, CGraph* graph, std::vector<edge_t>& removed_edges){

  removed_edges.clear();

  for(const coord_t& robot : all_robots){

    if (robot == keep_robot) continue;

    std::vector<edge_t> redges = graph->remove_node(robot);
    removed_edges.insert(removed_edges.end(), redges.begin(), redges.end());
  }

}

void add_other_robot_connections_back(CGraph* graph, std::vector<edge_t>& removed_edges, const coord_t& keep_robot, const std::vector<coord_t>& all_robots){

  for (const coord_t& robot : all_robots){
    if (robot != keep_robot){
      graph->create_node(robot);
    }
  }

  for (const edge_t& edge : removed_edges){
    graph->add_directed_edge(std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
  }

}

std::tuple<distance_t, distance_t> distance_heuristic(CGraph& graph, const std::vector<coord_t>& given_robot_positions, const std::vector<coord_t>& shelter_positions){

  std::vector<coord_t> robot_positions = given_robot_positions;
  std::vector<coord_t> remaining_shelters;

  distance_t max_dist = 0;
  distance_t dist_sum = 0;

  for(int i = 0; i < shelter_positions.size(); i++){

    const coord_t& shelter = shelter_positions[i];
    auto it = std::find(robot_positions.begin(), robot_positions.end(), shelter);

    if (it == robot_positions.end()){
      remaining_shelters.push_back(shelter);
    }
    else{
      robot_positions.erase(std::find(robot_positions.begin(), robot_positions.end(), shelter));
    }

  }

  CGraph::A_STAR astar(manhattan_heuristic);

  for (const coord_t& robot : robot_positions){

    //removing edges
    std::vector<edge_t> removed_edges;

    remove_other_robot_connections(robot, robot_positions, &graph, removed_edges);

    distance_t min_dist = std::numeric_limits<distance_t>::max();
    coord_t min_shelter;

    for(const coord_t& shelter : remaining_shelters){

      auto result = astar(graph.get_node(robot), graph.get_node(shelter));

      distance_t mdist = std::get<0>(result);

      if (mdist < min_dist){

        min_dist = mdist;
        min_shelter = shelter;
      }

    }

    remaining_shelters.erase(std::find(remaining_shelters.begin(), remaining_shelters.end(), min_shelter));

    if (min_dist > max_dist){
      max_dist = min_dist;
    }

    dist_sum += min_dist;


    add_other_robot_connections_back(&graph, removed_edges, robot, robot_positions);

  }

  return std::make_tuple(max_dist, dist_sum);
}

__int128 solve(){

  std::vector<CGrid> grids;

  get_input(grids);

  __int128 min_paths = 1;

  for (const CGrid& grid : grids){
    //making generic grids


    __int128 min_grid = (move_robots_to_shelter(grid));
    min_paths *= min_grid;

    std::cout << aoc::to_string(min_grid) << "\n";

  }

  return min_paths;
}
