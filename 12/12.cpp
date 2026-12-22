#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <unordered_map>
#include <regex>
#include <queue>

#include "../aoc_std.h"

const char TILE = '.';
const char OBSTACLE = '#';

const __int128 INFINITY = std::numeric_limits<__int128>::max();

struct RecursiveGrid;
struct FullyExpandedGrid;
class Node;

using number_t = __int128;
using pos_t = aoc::pos_t<number_t>;
using CGrid = aoc::Grid2D<char>;

const std::function<std::string(const number_t&)> number_t_to_string = [](const __int128& n){return aoc::to_string(n);};
const std::function<std::string(const pos_t&)> pos_t_to_string = [](const pos_t& pos){
                                                                                          std::string s;
                                                                                          return s + "(" + number_t_to_string(pos.x) + ", "+number_t_to_string(pos.y) + ")";};

struct RecursiveGrid{

  char name;

  CGrid recursive_grid;
  CGrid mundane_grid;

};

struct FullyExpandedGrid{

  int n_expansions;
  char start_grid_name;

  std::unordered_map<char, std::shared_ptr<RecursiveGrid>> grids;

  char& at(const number_t&, const number_t&) const;
  char& operator[](const pos_t&) const;

  number_t width() const;
  number_t height() const;

};

class Node{

  public:

    struct connection_t;

    using connection_matrix_t = std::unordered_map<__int128, std::vector<struct connection_t>>;
    //maps an entry point to a list of exit points, sorted by distance ascending

  public:

    struct connection_t{

      __int128 exit_point;
      __int128 distance;

      bool operator<(const struct connection_t&) const;
    };


  protected:

    std::unordered_set<__int128> entry_points;
    std::unordered_set<__int128> exit_points;
    std::unordered_set<__int128> top_points;
    std::unordered_set<__int128> bottom_points;

    connection_matrix_t entry_points_to_exit_points;
    connection_matrix_t bottom_points_to_exit_points;
    connection_matrix_t entry_points_to_top_points;

    //we only need to know the entry and bottom points to exit points
    size_t width;
    size_t height;

  public:

    static std::string to_string(const connection_matrix_t&);

    static bool is_exit_point(const CGrid&, const pos_t&);
    static bool is_top_point(const CGrid&, const pos_t&);

    static void run_to_exit(
                              const CGrid&,
                              const pos_t&,
                              const std::function<bool(const CGrid&, const pos_t&)>&,
                              bool use_y,
                              std::vector<struct connection_t>&
                            );

    static void from_mundane_grid(const CGrid&, Node&);

    static void compare_connection_matrices(
                                              const connection_matrix_t&,
                                              const connection_matrix_t&,
                                              connection_matrix_t&
                                            );
    static void get_connection_matrix(
                                        const connection_matrix_t&, //entry to connection
                                        const connection_matrix_t&,  //connection to exit
                                        connection_matrix_t&,
                                        __int128 = 0
                                      );

    static void connect_horizontally(const Node&, const Node&, Node&);
    static void connect_vertically(const Node&, const Node&, Node&);

    Node();
    Node(const Node&) = default;

    size_t get_width() const;
    size_t get_height() const;

    std::string to_string() const;

};


void get_input(struct FullyExpandedGrid&);
void get_nodes(const struct FullyExpandedGrid&, std::unordered_map<char, std::shared_ptr<Node>>&);
number_t solve();

int main(int argc, char** argv){

  std::cout << number_t_to_string(solve()) << "\n";

  return 0;
}

void get_input(struct FullyExpandedGrid& fgrid){

  fgrid.n_expansions = 8;
  fgrid.start_grid_name = 'T';

  enum input_state_t{

    NEW_GRID_EXPECTED,
    RECURSIVE_PAUSE,
    PROCESSING_RECURSIVE_GRID,
    PROCESSING_MUNDANE_GRID

  };

  enum input_state_t input_state = input_state_t::NEW_GRID_EXPECTED;
  std::regex roomname_regex(R"(Room\s\"(\w)\"(.*))");
  std::string line;

  std::shared_ptr<struct RecursiveGrid> current_grid = nullptr;

  while (std::getline(std::cin, line)){

    if (line.empty()){
        switch (input_state){
          case input_state_t::NEW_GRID_EXPECTED: break;
          case input_state_t::RECURSIVE_PAUSE: input_state = input_state_t::PROCESSING_RECURSIVE_GRID; break;
          case input_state_t::PROCESSING_RECURSIVE_GRID: input_state = input_state_t::PROCESSING_MUNDANE_GRID; break;
          case input_state_t::PROCESSING_MUNDANE_GRID: {
                                                          fgrid.grids[current_grid->name] = current_grid;
                                                          current_grid = nullptr;

                                                          input_state = input_state_t::NEW_GRID_EXPECTED;
                                                          break;
                                                        };
          default: continue; break;
        }
        continue;
    }

    switch (input_state){

      case input_state_t::NEW_GRID_EXPECTED: {
                                                current_grid = std::make_shared<struct RecursiveGrid>();
                                                std::smatch sm;
                                                std::regex_match(line, sm, roomname_regex);
                                                std::string rname = sm[1];
                                                char roomname = rname[0];

                                                current_grid->name = roomname;
                                                input_state = input_state_t::RECURSIVE_PAUSE;
                                                break;
                                              };

      case input_state_t::PROCESSING_RECURSIVE_GRID: {

                                                        current_grid->recursive_grid << line;
                                                        break;
                                                      };
      case input_state_t::PROCESSING_MUNDANE_GRID: {
                                                      current_grid->mundane_grid << line;
                                                      break;
                                                      };


    }


  }

  fgrid.grids[current_grid->name] = current_grid;
}

void get_nodes(const struct FullyExpandedGrid& fgrid, std::unordered_map<char, std::shared_ptr<Node>>& nodes){

  nodes.clear();

  for(const auto& rgrid : fgrid.grids){

    std::shared_ptr<Node> node = std::make_shared<Node>();
    Node::from_mundane_grid(rgrid.second->mundane_grid, *node);

    nodes[rgrid.first] = node;
  }

}

number_t solve(){

  struct FullyExpandedGrid fgrid;
  get_input(fgrid);

  std::unordered_map<char, std::shared_ptr<Node>> nodes;
  get_nodes(fgrid, nodes);

  const std::shared_ptr<Node>& tnode = nodes['T'];

  std::shared_ptr<Node> new_node = std::make_shared<Node>();

  Node::connect_horizontally(*tnode, *tnode, *new_node);

  std::cout << "EEE" << "\n";

  std::cout << (new_node->to_string()) << "\n";

  return 0;
}

bool Node::connection_t::operator<(const typename Node::connection_t& other) const {
  return (this->distance < other.distance);
}

Node::Node(){}

size_t Node::get_width() const {return width;}
size_t Node::get_height() const {return height;}

bool Node::is_exit_point(const CGrid& mundane_grid, const pos_t& pos){
  return (pos.x == (mundane_grid.width(0) - 1));
}
bool Node::is_top_point(const CGrid& mundane_grid, const pos_t& pos){
  return (pos.y == 0);
}

std::string Node::to_string(const typename Node::connection_matrix_t& cmatrix) {

  std::string s;

  for (const auto& p : cmatrix){

    const __int128& entry = p.first;
    const std::vector<struct connection_t>& conn = p.second;

    for (const struct connection_t& cc : conn){

      s += aoc::to_string(entry) + " -> " + aoc::to_string(cc.exit_point) + ": " + aoc::to_string(cc.distance) + "\n";

    }

    s += "\n\n";

  }
  return std::move(s);
}

std::string Node::to_string() const {

  std::string s;

  s += "ENTRY POINTS: \n-----------------\n\n";

  for(const __int128& p : entry_points){
    s += aoc::to_string(p) + "\n";
  }
  s += "\n\n";

  s += "EXIT POINTS: \n-----------------\n\n";

  for(const __int128& p : exit_points){
    s += aoc::to_string(p) + "\n";
  }
  s += "\n\n";

  s += "TOP POINTS: \n-----------------\n\n";

  for(const __int128& p : top_points){
    s += aoc::to_string(p) + "\n";
  }
  s += "\n\n";

  s += "BOTTOM POINTS: \n-----------------\n\n";

  for(const __int128& p : bottom_points){
    s += aoc::to_string(p) + "\n";
  }
  s += "\n\n";

  s += "ENTRY -> EXIT\n----------------\n\n";

  for(const __int128& p : entry_points){

    const std::vector<struct connection_t>& vec = entry_points_to_exit_points.at(p);

    for(const struct connection_t& conn : vec){
      s += aoc::to_string(p) + " -> " + aoc::to_string(conn.exit_point) + ": " + aoc::to_string(conn.distance) + "\n";
    }

    s += "\n\n";
  }

  s += "BOTTOM -> EXIT\n----------------\n\n";

  for(const __int128& p : bottom_points){

    const std::vector<struct connection_t>& vec = bottom_points_to_exit_points.at(p);

    for(const struct connection_t& conn : vec){
      s += aoc::to_string(p) + " -> " + aoc::to_string(conn.exit_point) + ": " + aoc::to_string(conn.distance) + "\n";
    }

    s += "\n\n";
  }

  s += "ENTRY -> TOP\n----------------\n\n";

  for(const __int128& p : entry_points){

    const std::vector<struct connection_t>& vec = entry_points_to_top_points.at(p);

    for(const struct connection_t& conn : vec){
      s += aoc::to_string(p) + " -> " + aoc::to_string(conn.exit_point) + ": " + aoc::to_string(conn.distance) + "\n";
    }

    s += "\n\n";
  }

  return s;
}

void Node::run_to_exit(
                        const CGrid& mundane_grid,
                        const pos_t& start_pos,
                        const std::function<bool(const CGrid&, const pos_t&)>& is_exit,
                        bool use_y,
                        std::vector<typename Node::connection_t>& output
                      ){

  std::vector<pos_t> offsets {
                                {-1, 0},
                                {1, 0},
                                {0, 1},
                                {0, -1}
                              };

  std::unordered_map<pos_t, __int128> min_distances;

  output.clear();

  std::unordered_set<pos_t> end_positions_reached;
  std::queue<pos_t> queued_positions;
  queued_positions.push(start_pos);

  __int128 width = mundane_grid.width(0);

  min_distances[start_pos] = 0;

  while (!queued_positions.empty()){

    pos_t pos = std::move(queued_positions.front());
    queued_positions.pop();

    if (is_exit(mundane_grid, pos)){
      end_positions_reached.insert(pos);
      continue;
    }

    for(const pos_t& off : offsets){

      pos_t new_pos = (pos + off);

      if (!mundane_grid.inside(new_pos) || mundane_grid[new_pos] == OBSTACLE) continue;
      if (min_distances.contains(new_pos) && (min_distances[pos] + 1) >= min_distances[new_pos]) continue;

      min_distances[new_pos] = (min_distances[pos] + 1);
      queued_positions.push(new_pos);

    }

  }

  //now getting the min distances to the exit
  for (const pos_t& pos : end_positions_reached){
    output.push_back({(use_y ? pos.y : pos.x), min_distances[pos]});
  }

  std::sort(
              output.begin(),
              output.end()
            );

}

void Node::from_mundane_grid(const CGrid& mundane_grid, Node& output_node) {

  output_node.entry_points.clear();
  output_node.top_points.clear();
  output_node.exit_points.clear();
  output_node.bottom_points.clear();

  output_node.entry_points_to_exit_points.clear();
  output_node.bottom_points_to_exit_points.clear();

  __int128 height = mundane_grid.height();
  __int128 width = mundane_grid.width(0);

  output_node.width = width;
  output_node.height = height;

  //getting all entries
  for(__int128 y = 0; y < height; y++){

    pos_t entry_p {0, y};
    pos_t exit_p {width-1, y};

    if (mundane_grid[entry_p] == TILE) output_node.entry_points.insert(y);
    if (mundane_grid[exit_p] == TILE) output_node.exit_points.insert(y);
  }

  for(__int128 x = 0; x < width; x++){

    pos_t top_p {x, 0};
    pos_t bottom_p {x, height-1};

    if (mundane_grid[top_p] == TILE) output_node.top_points.insert(x);
    if (mundane_grid[bottom_p] == TILE) output_node.bottom_points.insert(x);
  }

  for (const __int128& idx : output_node.entry_points){

    std::vector<struct Node::connection_t> vec;
    Node::run_to_exit(mundane_grid, {0, idx}, Node::is_exit_point, true, vec);
    output_node.entry_points_to_exit_points[idx] = vec;
  }

  for (const __int128& idx : output_node.bottom_points){

    std::vector<struct Node::connection_t> vec;
    Node::run_to_exit(mundane_grid, {idx, (height-1)}, Node::is_exit_point, true, vec);
    output_node.bottom_points_to_exit_points[idx] = vec;
  }

  for (const __int128& idx : output_node.entry_points){

    std::vector<struct Node::connection_t> vec;
    Node::run_to_exit(mundane_grid, {0, idx}, Node::is_top_point, false, vec);
    output_node.entry_points_to_top_points[idx] = vec;
  }


}

void Node::compare_connection_matrices(
                                          const typename Node::connection_matrix_t& m1,
                                          const typename Node::connection_matrix_t& m2,
                                          typename Node::connection_matrix_t& output_matrix
                                        ){

  output_matrix.clear();

  std::unordered_set<__int128> keys;

  for (const auto& K : m1) keys.insert(K.first);
  for(const auto& K : m2) keys.insert(K.first);

  for(const __int128& K : keys){

    if (!m1.contains(K)) output_matrix[K] = m2.at(K);
    else if (!m2.contains(K)) output_matrix[K] = m1.at(K);
    else {

      std::unordered_map<__int128, __int128> min_dists;

      for (const struct connection_t& cc : m1.at(K)){
        if (!min_dists.contains(cc.exit_point)) min_dists[cc.exit_point] = cc.distance;
        else if (cc.distance < min_dists[cc.exit_point]) min_dists[cc.exit_point] = cc.distance;
      }
      for (const struct connection_t& cc : m2.at(K)){
        if (!min_dists.contains(cc.exit_point)) min_dists[cc.exit_point] = cc.distance;
        else if (cc.distance < min_dists[cc.exit_point]) min_dists[cc.exit_point] = cc.distance;
      }

      std::vector<struct connection_t> conns;

      for(const auto& p : min_dists) conns.push_back({p.first, p.second});
      std::sort(conns.begin(), conns.end());

      output_matrix[K] = conns;
    }


  }
}

void Node::get_connection_matrix(
                                    const typename Node::connection_matrix_t& entry_to_connection, //entry to connection
                                    const typename Node::connection_matrix_t& connection_to_exit,  //connection to exit
                                    typename Node::connection_matrix_t& output_matrix,
                                    __int128 offset
                                  ){

    output_matrix.clear();
    for (const auto& entry_pair : entry_to_connection){

      const __int128& entry_point = entry_pair.first;
      const std::vector<struct connection_t>& entry_conns = entry_to_connection.at(entry_point);

      std::unordered_map<__int128, __int128> exit_point_to_min_dist;

      for(const struct connection_t& connection_point : entry_conns){

        for(const struct connection_t& exit_point : connection_to_exit.at(connection_point.exit_point)){

          __int128 full_distance = (connection_point.distance + exit_point.distance + 1);

          if (!exit_point_to_min_dist.contains(exit_point.exit_point))
              exit_point_to_min_dist[exit_point.exit_point] = full_distance;
          else if (full_distance < exit_point_to_min_dist[exit_point.exit_point])
              exit_point_to_min_dist[exit_point.exit_point] = full_distance;
        }

      }

      std::vector<struct connection_t> output_vec;

      for (const auto& minpair : exit_point_to_min_dist) output_vec.push_back({minpair.first + offset, minpair.second});
      std::sort(output_vec.begin(), output_vec.end());

      output_matrix[entry_point] = std::move(output_vec);
    }

}

void Node::connect_horizontally(const Node& left_node, const Node& right_node, Node& output_node){

  if (left_node.height != right_node.height) throw std::runtime_error("Left and right node have to have the same height!");

  connection_matrix_t entry_points_to_exit_points;
  connection_matrix_t bottom_points_to_exit_points;
  connection_matrix_t entry_points_to_top_points;

  //entry points to exit points
  Node::get_connection_matrix(left_node.entry_points_to_exit_points, right_node.entry_points_to_exit_points, entry_points_to_exit_points);
  //bottom points to exit points
  Node::get_connection_matrix(left_node.bottom_points_to_exit_points, right_node.entry_points_to_exit_points, bottom_points_to_exit_points);
  //entry points to top points
  Node::get_connection_matrix(left_node.entry_points_to_exit_points, right_node.entry_points_to_top_points, entry_points_to_top_points, left_node.width);

  for(const auto& p : right_node.bottom_points_to_exit_points) {

    bottom_points_to_exit_points[p.first + left_node.width] = right_node.bottom_points_to_exit_points.at(p.first);

  }

  for(const auto& p : left_node.entry_points_to_top_points) {

    entry_points_to_top_points[p.first].insert(
                                                entry_points_to_top_points[p.first].end(),
                                                p.second.begin(),
                                                p.second.end()
                                                );

  }

  output_node.width = left_node.width + right_node.width;
  output_node.height = left_node.height;

  output_node.entry_points = left_node.entry_points;
  output_node.exit_points = right_node.exit_points;

  output_node.top_points.clear();
  for(const __int128& top : left_node.top_points) output_node.top_points.insert(top);
  for(const __int128& top : right_node.top_points) output_node.top_points.insert(top + left_node.width);

  output_node.bottom_points.clear();
  for(const __int128& bottom : left_node.bottom_points) output_node.bottom_points.insert(bottom);
  for(const __int128& bottom : right_node.bottom_points) output_node.bottom_points.insert(bottom + left_node.width);


  output_node.entry_points_to_exit_points = std::move(entry_points_to_exit_points);
  output_node.bottom_points_to_exit_points = std::move(bottom_points_to_exit_points);
  output_node.entry_points_to_top_points = std::move(entry_points_to_top_points);
}

void Node::connect_vertically(const Node& top_node, const Node& bottom_node, Node& output_node){

  if (top_node.width != bottom_node.width) throw std::runtime_error("Left and right node have to have the same width!");

  connection_matrix_t entry_points_to_exit_points;
  connection_matrix_t bottom_points_to_exit_points;
  connection_matrix_t entry_points_to_top_points;

  //calculate top entry points to bottom entry points by using:
  //top left -> top right -> bottom right
  //top left -> bottom left -> bottom right

  output_node.entry_points_to_exit_points = std::move(entry_points_to_exit_points);
  output_node.bottom_points_to_exit_points = std::move(bottom_points_to_exit_points);
  output_node.entry_points_to_top_points = std::move(entry_points_to_top_points);
}
