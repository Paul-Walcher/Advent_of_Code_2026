#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <regex>
#include <queue>

#include "../aoc_std.h"

const char TILE = '.';
const char OBSTACLE = '#';

struct RecursiveGrid;
struct FullyExpandedGrid;
class Node;

using number_t = __int128;
using pos_t = aoc::pos_t<number_t>;
using CGrid = aoc::Grid2D<char>;

const std::function<std::string(const number_t&)> number_t_to_string = [](const __int128& n){return aoc::to_string(n);};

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

    enum exit_t{
      TOP,
      RIGHT,
      BOTTOM
    };

    struct connection_t;

    using entrance_connection_set_t = std::unordered_map<pos_t, std::unordered_map<enum exit_t, std::unordered_set<struct connection_t>>>;
    using exit_connection_set_t = std::unordered_map<enum exit_t, std::unordered_map<pos_t, struct connection_t>>;

  protected:

    entrance_connection_set_t entrance_pos_to_minimal_exit;
    //maps: entrance position -> exit type -> minimal reachable exits from this entrance point
    exit_connection_set_t minimal_exit_to_entrance_pos;
    //maps: exit type -> exit point -> entrance point with min distance

    size_t horizontal_stack_size = 1;
    size_t vertical_stack_size = 1;

  public:


    struct connection_t{

      pos_t entrance_pos;
      pos_t exit_pos;

      __int128 distance;

      bool operator==(const struct connection_t& other) const {
        return (entrance_pos == other.entrance_pos && exit_pos == other.exit_pos && distance == other.distance);
      }
    };

    static void from_mundane_grid(const CGrid&, Node&);
    static void stack_nodes_horizontal(const Node&, const Node&, Node&);
    static void stack_nodes_vertical(const Node&, const Node&, Node&);

    Node();

    const entrance_connection_set_t& get_entrance_set() const;
    const exit_connection_set_t& get_exit_set() const;

    size_t get_horizontal_stack_size() const;
    size_t get_vertical_stack_size() const;


};


std::string pos_t_to_string(const pos_t&);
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
}

number_t solve(){

  struct FullyExpandedGrid fgrid;
  get_input(fgrid);

  std::vector<std::shared_ptr<Node>> nodes;


  return 0;
}

const typename Node::entrance_connection_set_t& Node::get_entrance_set() const{
  return entrance_pos_to_minimal_exit;
}
const typename Node::exit_connection_set_t& Node::get_exit_set() const{
  return minimal_exit_to_entrance_pos;
}

size_t Node::get_horizontal_stack_size() const{
  return horizontal_stack_size;
}
size_t Node::get_vertical_stack_size() const{
  return vertical_stack_size;
}

Node::Node(){}

void Node::from_mundane_grid(const CGrid& mundane_grid, Node& output_node){

}

std::string pos_t_to_string(const pos_t& pos){

  std::string s;

  s += "(" + aoc::to_string(pos.x);
  s += ", ";
  s += aoc::to_string(pos.y);
  s += ")";
  return s;
}

template<>
struct std::hash<typename Node::connection_t>{

  size_t operator()(const typename Node::connection_t& conn) const {

    size_t ent = std::hash<pos_t>()(conn.entrance_pos);
    size_t ext = std::hash<pos_t>()(conn.exit_pos);
    size_t dst = std::hash<__int128>()(conn.distance);

    return (aoc::combine_hash(ent, aoc::combine_hash(ext, dst)));
  }

};
