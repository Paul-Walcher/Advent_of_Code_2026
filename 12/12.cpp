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

    using connection_matrix_t = std::unordered_map<pos_t, std::unordered_map<pos_t, __int128>>;

  public:

    struct connection_t{
      pos_t start;
      pos_t end;

      __int128 distance;
    };

  protected:


    connection_matrix_t connections;

    __int128 x;
    __int128 y;

    size_t width;
    size_t height;


    void filter_entries(std::unordered_set<pos_t>&, const std::function<bool(const pos_t&)>&) const;

  public:

    static void from_mundane_grid(const CGrid&, Node&);
    static void connect_horizontally(const Node&, const Node&, Node&);
    static void connect_vertically(const Node&, const Node&, Node&);

    Node();

    const connection_matrix_t& get_connections() const;

    size_t get_width() const;
    size_t get_height() const;

    __int128 get_x() const;
    __int128 get_y() const;

    void get_left_entries(std::unordered_set<pos_t>&) const;
    void get_top_entries(std::unordered_set<pos_t>&) const;
    void get_right_entries(std::unordered_set<pos_t>&) const;
    void get_bottom_entries(std::unordered_set<pos_t>&) const;
};


void get_nodes(const struct FullyExpandedGrid&, std::unordered_map<char, std::shared_ptr<Node>>&);
void expand_nodes(const struct FullyExpandedGrid&, std::unordered_map<char, std::shared_ptr<Node>>&);
void get_input(struct FullyExpandedGrid&);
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

number_t solve(){

  struct FullyExpandedGrid fgrid;
  get_input(fgrid);

  std::unordered_map<char, std::shared_ptr<Node>> nodes;

  get_nodes(fgrid, nodes);

  for(int i = 0; i < fgrid.n_expansions; i++) expand_nodes(fgrid, nodes);


  return 0;
}

void get_nodes(const struct FullyExpandedGrid& fgrid, std::unordered_map<char, std::shared_ptr<Node>>& char_to_node){

  char_to_node.clear();

  for(const auto& grid : fgrid.grids){

    char name = grid.first;

    const std::shared_ptr<struct RecursiveGrid>& rgrid = grid.second;

    std::shared_ptr<Node> new_node = std::make_shared<Node>();

    Node::from_mundane_grid(rgrid->mundane_grid, *new_node);

    char_to_node[name] = new_node;

    std::cout << "NAME: " << name << "\n";

  }

}

void expand_nodes(
    const FullyExpandedGrid& fgrid,
    std::unordered_map<char, std::shared_ptr<Node>>& nodes
) {
    std::unordered_map<char, std::shared_ptr<Node>> new_nodes;
    new_nodes.reserve(fgrid.grids.size());

    // Retrieve an existing node without accidentally inserting one.
    auto get_node = [&](char name) -> const std::shared_ptr<Node>& {
        auto it = nodes.find(name);

        if (it == nodes.end()) {
            throw std::runtime_error(
                "Unknown room reference: [" + std::string(1, name) + "]"
            );
        }

        if (!it->second) {
            throw std::runtime_error(
                "Null node reference for room: [" + std::string(1, name) + "]"
            );
        }

        return it->second;
    };

    // Expand every declared room.
    for (const auto& [name, recursive_grid_ptr] : fgrid.grids) {

        if (!recursive_grid_ptr) {
            throw std::runtime_error(
                "Null recursive grid for room: [" + std::string(1, name) + "]"
            );
        }

        const CGrid& rgrid = recursive_grid_ptr->recursive_grid;

        const auto height = rgrid.height();

        if (height == 0) {
            throw std::runtime_error(
                "Empty recursive grid: [" + std::string(1, name) + "]"
            );
        }

        const auto width = rgrid.width(0);

        if (width == 0) {
            throw std::runtime_error(
                "Recursive grid has zero width: [" + std::string(1, name) + "]"
            );
        }

        // Construct horizontally expanded rows.
        std::vector<std::shared_ptr<Node>> rows;
        rows.reserve(height);

        for (__int128 i = 0; i < height; ++i) {

            std::shared_ptr<Node> rownode = get_node(rgrid[i][0]);

            for (__int128 j = 1; j < width; ++j) {

                std::shared_ptr<Node> new_node = std::make_shared<Node>();

                Node::connect_horizontally(
                    *rownode,
                    *get_node(rgrid[i][j]),
                    *new_node
                );

                rownode = std::move(new_node);
            }

            rows.push_back(std::move(rownode));
        }

        // Connect the expanded rows vertically.
        std::shared_ptr<Node> gridnode = rows.front();

        for (std::size_t i = 1; i < rows.size(); ++i) {

            std::shared_ptr<Node> new_node = std::make_shared<Node>();

            Node::connect_vertically(
                *gridnode,
                *rows[i],
                *new_node
            );

            gridnode = std::move(new_node);
        }

        new_nodes.emplace(name, std::move(gridnode));
    }

    // Replace the old nodes only after every expansion succeeded.
    nodes = std::move(new_nodes);
}

const typename Node::connection_matrix_t& Node::get_connections() const {
  return connections;
}

Node::Node(){}

//general functions
void Node::from_mundane_grid(const CGrid& mundane_grid, Node& node){


  //finding all possible start and end nodes
  node.connections.clear();

  int width = mundane_grid.width(0);
  int height = mundane_grid.height();

  std::unordered_set<pos_t> entry_points;

  for(int i = 0; i < height; i++){

    pos_t left {0, i};
    pos_t right {width-1, i};

    std::unordered_map<pos_t, __int128> mpl, mpr;

    if (mundane_grid[left] == TILE) {node.connections[left] = mpl; entry_points.insert(left);}
    if (mundane_grid[right] == TILE) {node.connections[right] = mpr; entry_points.insert(right);}

  }

  for(int i = 0; i < width; i++){

    pos_t left {i, 0};
    pos_t right {i, height-1};

    std::unordered_map<pos_t, __int128> mpl, mpr;

    if (mundane_grid[left] == TILE) {node.connections[left] = mpl; entry_points.insert(left);}
    if (mundane_grid[right] == TILE) {node.connections[right] = mpr; entry_points.insert(right);}

  }

  for(const pos_t& pos : entry_points){
    for(const pos_t& pos2 : entry_points){
      if (pos == pos2) node.connections[pos][pos2] = 0;
      else node.connections[pos][pos2] = INFINITY;
    }
  }

  struct path_tile_t{

    pos_t current_pos;
    __int128 distance;
  };

  std::vector<pos_t> offsets = {
                                  {-1, 0},
                                  {0, 1},
                                  {1, 0},
                                  {0, -1}
                                  };

  for (const pos_t& pos : entry_points){

    std::queue<struct path_tile_t> tiles;

    struct path_tile_t start_pos {pos, 0};
    tiles.push(start_pos);

    std::unordered_map<pos_t, __int128> min_reached;
    min_reached[start_pos.current_pos] = 0;

    while (!tiles.empty()){

      struct path_tile_t ptile = std::move(tiles.front());
      tiles.pop();

      if (entry_points.contains(ptile.current_pos) && ptile.distance < node.connections[pos][ptile.current_pos]){
        node.connections[pos][ptile.current_pos] = ptile.distance;
      }

      for(const pos_t& off : offsets){

        pos_t new_pos = ptile.current_pos + off;

        if (!mundane_grid.inside(new_pos) || mundane_grid[new_pos] == OBSTACLE) continue;
        if (min_reached.contains(new_pos) && min_reached[new_pos] < ptile.distance + 1) continue;

        struct path_tile_t new_ptile {new_pos, ptile.distance + 1};

        min_reached[new_pos] = ptile.distance+1;

        tiles.push(new_ptile);
      }

    }

  }



  node.width = width;
  node.height = height;
  node.x = 0;
  node.y = 0;
}

void Node::filter_entries(std::unordered_set<pos_t>& mp, const std::function<bool(const pos_t&)>& choose_func) const {

  for(const auto& p : connections){
    if (choose_func(p.first)) mp.insert(p.first);
  }

}

void Node::get_left_entries(std::unordered_set<pos_t>& s) const{
  filter_entries(s, [&](const pos_t& pos){return (pos.x == 0);});
}
void Node::get_top_entries(std::unordered_set<pos_t>& s) const{
  filter_entries(s, [&](const pos_t& pos){return (pos.y == 0);});
}
void Node::get_right_entries(std::unordered_set<pos_t>& s) const{
  filter_entries(s, [&](const pos_t& pos){return (pos.x == (width-1));});
}
void Node::get_bottom_entries(std::unordered_set<pos_t>& s) const{
  filter_entries(s, [&](const pos_t& pos){return (pos.y == (height-1));});
}

size_t Node::get_width() const {
  return width;
}

size_t Node::get_height() const {
  return height;
}

__int128 Node::get_x() const {
  return x;
}

__int128 Node::get_y() const {
  return y;
}

void Node::connect_horizontally(const Node& left_node, const Node& right_node, Node& output){

  if (left_node.height != right_node.height) throw std::runtime_error("Both nodes need to be of the same height!");
  if (left_node.x != right_node.x) throw std::runtime_error("Both nodes need to be in the same x-space.");

  std::unordered_set<pos_t> left_node_left_entries;
  std::unordered_set<pos_t> left_node_top_entries;
  std::unordered_set<pos_t> node_connection_entries;
  std::unordered_set<pos_t> left_node_bottom_entries;

  std::unordered_set<pos_t> right_node_top_entries;
  std::unordered_set<pos_t> right_node_right_entries;
  std::unordered_set<pos_t> right_node_bottom_entries;

  left_node.get_left_entries(left_node_left_entries);
  left_node.get_top_entries(left_node_top_entries);
  left_node.get_right_entries(node_connection_entries);
  left_node.get_bottom_entries(left_node_bottom_entries);

  right_node.get_top_entries(right_node_top_entries);
  right_node.get_right_entries(right_node_right_entries);
  right_node.get_bottom_entries(right_node_bottom_entries);

  std::unordered_set<pos_t> left_node_entries;
  std::unordered_set<pos_t> prev_right_node_entries;

  left_node_entries.merge(left_node_left_entries);
  left_node_entries.merge(left_node_top_entries);
  left_node_entries.merge(left_node_bottom_entries);

  prev_right_node_entries.merge(right_node_right_entries);
  prev_right_node_entries.merge(right_node_top_entries);
  prev_right_node_entries.merge(right_node_bottom_entries);

  const connection_matrix_t& left_node_connections = left_node.get_connections();
  const connection_matrix_t& prev_right_node_connections = right_node.get_connections();

  std::unordered_set<pos_t> right_node_entries;
  connection_matrix_t right_node_connections;

  for(const auto& p1 : prev_right_node_connections){

    const pos_t& prev = p1.first;
    pos_t new_pos {prev.x + left_node.width, prev.y};

    for(const auto& p2 : prev_right_node_connections){

      const pos_t& other_prev = p2.first;

      pos_t second_pos {other_prev.x + left_node.width, other_prev.y};

      if (!right_node_connections.contains(new_pos)){
        std::unordered_map<pos_t, __int128> mp;
        right_node_connections[new_pos] = mp;
      }
      right_node_connections[new_pos][second_pos] = prev_right_node_connections.at(prev).at(other_prev);
    }

  }

  for (const pos_t& pos : prev_right_node_entries){
    pos_t new_pos {pos.x + left_node.width, pos.y};
    right_node_entries.insert(new_pos);
  }


  connection_matrix_t new_connection_matrix;

  //adding the already known min connections
  for(const pos_t& pos1 : left_node_entries){
    for (const pos_t& pos2 : left_node_entries){

      if (!new_connection_matrix.contains(pos1)){
        std::unordered_map<pos_t, __int128> mp;
        new_connection_matrix[pos1] = mp;
      }
      new_connection_matrix[pos1][pos2] = left_node_connections.at(pos1).at(pos2);
    }
  }

  for(const pos_t& pos1 : right_node_entries){
    for (const pos_t& pos2 : right_node_entries){

      if (!new_connection_matrix.contains(pos1)){
        std::unordered_map<pos_t, __int128> mp;
        new_connection_matrix[pos1] = mp;
      }

      new_connection_matrix[pos1][pos2] = right_node_connections.at(pos1).at(pos2);
    }
  }


  for(const pos_t& left_entry : left_node_entries){
    for (const pos_t& right_entry : right_node_entries){

      //finding the min connection
      __int128 mindist = INFINITY;

      for(const pos_t& connection : node_connection_entries){

        __int128 dist = INFINITY;

        pos_t altered_connection {connection.x + left_node.width, connection.y};

        __int128 ldist = left_node_connections.at(left_entry).at(connection);
        __int128 rdist = right_node_connections.at(altered_connection).at(right_entry);

        if (ldist != INFINITY && rdist != INFINITY){
          if ((ldist + rdist + 1) < mindist) mindist = (ldist + rdist + 1);
        }
      }

      new_connection_matrix[left_entry][right_entry] = mindist;
      new_connection_matrix[right_entry][left_entry] = mindist;
    }
  }

  output.width = left_node.width + right_node.width;
  output.height = right_node.height;
  output.x = left_node.x;
  output.y = left_node.y;
  output.connections = new_connection_matrix;

}

void Node::connect_vertically(const Node& top_node, const Node& bottom_node, Node& output){

  if (top_node.width != bottom_node.width) throw std::runtime_error("Both nodes need to be of the same width!");
  if (top_node.y != bottom_node.y) throw std::runtime_error("Both nodes need to be in the same y-space.");

  std::unordered_set<pos_t> top_node_left_entries;
  std::unordered_set<pos_t> top_node_top_entries;
  std::unordered_set<pos_t> node_connection_entries;
  std::unordered_set<pos_t> top_node_bottom_entries;

  std::unordered_set<pos_t> bottom_node_top_entries;
  std::unordered_set<pos_t> bottom_node_right_entries;
  std::unordered_set<pos_t> bottom_node_bottom_entries;

  top_node.get_left_entries(top_node_left_entries);
  top_node.get_top_entries(top_node_top_entries);
  top_node.get_right_entries(node_connection_entries);
  top_node.get_bottom_entries(top_node_bottom_entries);

  bottom_node.get_top_entries(bottom_node_top_entries);
  bottom_node.get_right_entries(bottom_node_right_entries);
  bottom_node.get_bottom_entries(bottom_node_bottom_entries);

  std::unordered_set<pos_t> top_node_entries;
  std::unordered_set<pos_t> prev_bottom_node_entries;

  top_node_entries.merge(top_node_left_entries);
  top_node_entries.merge(top_node_top_entries);
  top_node_entries.merge(top_node_bottom_entries);

  prev_bottom_node_entries.merge(bottom_node_right_entries);
  prev_bottom_node_entries.merge(bottom_node_top_entries);
  prev_bottom_node_entries.merge(bottom_node_bottom_entries);

  const connection_matrix_t& top_node_connections = top_node.get_connections();
  const connection_matrix_t& prev_bottom_node_connections = bottom_node.get_connections();

  std::unordered_set<pos_t> bottom_node_entries;
  connection_matrix_t bottom_node_connections;

  for(const auto& p1 : prev_bottom_node_connections){

    const pos_t& prev = p1.first;
    pos_t new_pos {prev.x, prev.y + top_node.height};

    for(const auto& p2 : prev_bottom_node_connections){

      const pos_t& other_prev = p2.first;

      pos_t second_pos {other_prev.x, other_prev.y + top_node.height};

      if (!bottom_node_connections.contains(new_pos)){
        std::unordered_map<pos_t, __int128> mp;
        bottom_node_connections[new_pos] = mp;
      }
      bottom_node_connections[new_pos][second_pos] = prev_bottom_node_connections.at(prev).at(other_prev);
    }

  }

  for (const pos_t& pos : prev_bottom_node_entries){
    pos_t new_pos {pos.x, pos.y + top_node.height};
    bottom_node_entries.insert(new_pos);
  }


  connection_matrix_t new_connection_matrix;

  //adding the already known min connections
  for(const pos_t& pos1 : top_node_entries){
    for (const pos_t& pos2 : top_node_entries){

      if (!new_connection_matrix.contains(pos1)){
        std::unordered_map<pos_t, __int128> mp;
        new_connection_matrix[pos1] = mp;
      }
      new_connection_matrix[pos1][pos2] = top_node_connections.at(pos1).at(pos2);
    }
  }

  for(const pos_t& pos1 : bottom_node_entries){
    for (const pos_t& pos2 : bottom_node_entries){

      if (!new_connection_matrix.contains(pos1)){
        std::unordered_map<pos_t, __int128> mp;
        new_connection_matrix[pos1] = mp;
      }

      new_connection_matrix[pos1][pos2] = bottom_node_connections.at(pos1).at(pos2);
    }
  }


  for(const pos_t& top_entry : top_node_entries){
    for (const pos_t& bottom_entry : bottom_node_entries){

      //finding the min connection
      __int128 mindist = INFINITY;

      for(const pos_t& connection : node_connection_entries){

        __int128 dist = INFINITY;

        pos_t altered_connection {connection.x, connection.y + top_node.height};

        __int128 ldist = top_node_connections.at(top_entry).at(connection);
        __int128 rdist = bottom_node_connections.at(altered_connection).at(bottom_entry);

        if (ldist != INFINITY && rdist != INFINITY){
          if ((ldist + rdist + 1) < mindist) mindist = (ldist + rdist + 1);
        }
      }

      new_connection_matrix[top_entry][bottom_entry] = mindist;
      new_connection_matrix[bottom_entry][top_entry] = mindist;
    }
  }

  output.width = top_node.width;
  output.height = top_node.height + bottom_node.height;
  output.x = top_node.x;
  output.y = top_node.y;
  output.connections = new_connection_matrix;

}
