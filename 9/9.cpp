#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>

#include "aoc_std.h"

typedef std::vector<std::vector<char>> grid_t;

const char OBSTACLE = '#';
const char BROKEN_TRACE = '.';
const char HORIZONTAL_TRACE = '-';
const char VERTICAL_TRACE = '|';
const char TL_CORNER = 'F';
const char TR_CORNER = '7';
const char BL_CORNER = 'L';
const char BR_CORNER = 'J';

std::map<const char, __int128> print_time_per_trace{
                                                    {'|', 2},
                                                    {'-', 3},
                                                    {'F', 5},
                                                    {'7', 7},
                                                    {'L', 11},
                                                    {'J', 13}
                                                  };

enum connection{
  //kinds of connections
  CONNECTION_IMPOSSIBLE,
  CONNECTION_POSSIBLE,
  CONNECTION_UNSURE
};

struct connection_status_t{

  //the connection status for a tile
  enum connection top, left, bottom, right;

};

struct pos_t{

  int x = 0;
  int y = 0;

};

void print_grid(grid_t&);
void get_grid(grid_t&);
bool inside(const grid_t&, const struct pos_t&);
void get_connection_status(const grid_t&, const struct pos_t&, struct connection_status_t&);
bool guess_additional_traces(grid_t&);

__int128 solve();

int main(int argc, char** argv){

  __int128 solution = solve();

  std::cout << aoc::__int128_to_string(solution) << "\n";

  return 0;
}

void print_grid(grid_t& grid){

  for (const std::vector<char>& V : grid){
    for (const char& c : V){
      std::cout << c;
    }
    std::cout << "\n";
  }

}

void get_grid(grid_t& grid){

  std::string line;

  while (std::getline(std::cin, line)){

    std::vector<char> row;

    for(const char& c : line){
      row.push_back(c);
    }

    grid.push_back(row);

  }

}

bool inside(const grid_t& grid, const struct pos_t& pos){

  int gwidth = grid[0].size();
  int gheight = grid.size();

  if (pos.x < 0 || pos.y < 0 || pos.x >= gwidth || pos.y >= gheight) return false;
  return true;
}

void get_connection_status(const grid_t& grid, const struct pos_t& pos, struct connection_status_t& cstatus){

  struct pos_t ptop, pleft, pbottom, pright;

  ptop.x = pos.x;
  ptop.y = pos.y - 1;

  pleft.x = pos.x - 1;
  pleft.y = pos.y;

  pbottom.x = pos.x;
  pbottom.y = pos.y + 1;

  pright.x = pos.x + 1;
  pright.y = pos.y;

  std::vector<const struct pos_t*> coords = {&ptop, &pleft, &pbottom, &pright};
  std::vector<enum connection*> cstatus_connections = {&cstatus.top, &cstatus.left, &cstatus.bottom, &cstatus.right};
  std::vector<std::vector<char>> connection_possible_traces = {
                                                                      {VERTICAL_TRACE, TL_CORNER, TR_CORNER},
                                                                      {HORIZONTAL_TRACE, TL_CORNER, BL_CORNER},
                                                                      {VERTICAL_TRACE, BL_CORNER, BR_CORNER},
                                                                      {HORIZONTAL_TRACE, TR_CORNER, BR_CORNER}
                                                                    };

  for(int i = 0; i < coords.size(); i++){

    const struct pos_t* const tpos = coords[i];
    enum connection* conn = cstatus_connections[i];
    const std::vector<char>& cpt = connection_possible_traces[i];

    if (!inside(grid, *tpos)){
      (*conn) = connection::CONNECTION_IMPOSSIBLE;
    }
    else{

      char tile = grid[tpos->y][tpos->x];

      if (tile == OBSTACLE) (*conn) = connection::CONNECTION_IMPOSSIBLE;
      else if (tile == BROKEN_TRACE) (*conn) = connection::CONNECTION_UNSURE;
      else{

        bool connection_set = false;
        for (const char& c : cpt){
          if (tile == c) {
            (*conn) = connection::CONNECTION_POSSIBLE;
            connection_set = true;
            break;
          }
        }

        if (!connection_set) (*conn) = connection::CONNECTION_IMPOSSIBLE;

      }

    }

  }

}

bool guess_additional_traces(grid_t& grid){
  //returns true if a change occured
  bool change_occured = false;

  int gwidth = grid[0].size();
  int gheight = grid.size();

  for(int y = 0; y < gheight; y++){
    for(int x = 0; x < gwidth; x++){

      char tile = grid[y][x];
      if (tile != BROKEN_TRACE) continue;

      struct pos_t pos{x, y};
      struct connection_status_t cst;

      get_connection_status(grid, pos, cst);

      std::vector<enum connection*> cst_conns = {&cst.top, &cst.left, &cst.bottom, &cst.right};

      int connections_possible = 0;
      int connections_impossible = 0;
      int connections_unsure = 0;

      for(const enum connection* conn : cst_conns){

        if ((*conn) == connection::CONNECTION_POSSIBLE) connections_possible++;
        if ((*conn) == connection::CONNECTION_IMPOSSIBLE) connections_impossible++;
        if ((*conn) == connection::CONNECTION_UNSURE) connections_unsure++;

      }

      if (connections_impossible == 2){
        //there must be connection, remove unsure
        for (enum connection* conn : cst_conns){
          if ((*conn) == connection::CONNECTION_UNSURE){
            (*conn) = connection::CONNECTION_POSSIBLE;
          }
        }
        connections_possible = 2;
      }

      if (connections_impossible >= 3){
        //no further connections possible
        grid[y][x] = OBSTACLE;
        change_occured = true;
      }

      if (connections_possible == 2){

        if (cst.top == connection::CONNECTION_POSSIBLE && cst.bottom == connection::CONNECTION_POSSIBLE){
          grid[y][x] = VERTICAL_TRACE;
          change_occured = true;
        }
        if (cst.left == connection::CONNECTION_POSSIBLE && cst.right == connection::CONNECTION_POSSIBLE){
          grid[y][x] = HORIZONTAL_TRACE;
          change_occured = true;
        }
        if (cst.top == connection::CONNECTION_POSSIBLE && cst.left == connection::CONNECTION_POSSIBLE){
          grid[y][x] = BR_CORNER;
          change_occured = true;
        }
        if (cst.top == connection::CONNECTION_POSSIBLE && cst.right == connection::CONNECTION_POSSIBLE){
          grid[y][x] = BL_CORNER;
          change_occured = true;
        }
        if (cst.bottom == connection::CONNECTION_POSSIBLE && cst.left == connection::CONNECTION_POSSIBLE){
          grid[y][x] = TR_CORNER;
          change_occured = true;
        }
        if (cst.bottom == connection::CONNECTION_POSSIBLE && cst.right == connection::CONNECTION_POSSIBLE){
          grid[y][x] = TL_CORNER;
          change_occured = true;
        }

      }

    }
  }

  return change_occured;
}

__int128 solve(){

  grid_t grid;
  get_grid(grid);

  int gwidth = grid[0].size();
  int gheight = grid.size();

  bool change_occured = true;
  while(change_occured){
    change_occured = guess_additional_traces(grid);
  }


  __int128 print_time = 0;

  for(int y = 0; y < gheight; y++){
    for(int x = 0; x < gwidth; x++){

        char tile = grid[y][x];

        if (print_time_per_trace.contains(tile)){

          print_time += print_time_per_trace[tile] * (1LL + static_cast<long long>(y) + 1000LL * static_cast<long long>(x));

        }

    }
  }

  return print_time;
}
