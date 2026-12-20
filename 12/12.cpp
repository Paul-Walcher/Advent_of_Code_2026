#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <unordered_map>
#include <regex>

#include "../aoc_std.h"

const char TILE = '.';
const char OBSTACLE = '#';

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

  for (const auto& p : fgrid.grids){
    std::cout << p.first << "\n";
  }

  return 0;
}
