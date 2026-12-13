#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <set>
#include <stack>
#include <tuple>

#include "aoc_std.h"

using aoc::pos_t;

typedef std::vector<std::vector<char>> grid_t;

const char OBSTACLE = '#';
const char BROKEN_TRACE = '.';
const char HORIZONTAL_TRACE = '-';
const char VERTICAL_TRACE = '|';
const char TL_CORNER = 'F';
const char TR_CORNER = '7';
const char BL_CORNER = 'L';
const char BR_CORNER = 'J';

std::vector<char> valid_traces = {
                                        HORIZONTAL_TRACE,
                                        VERTICAL_TRACE,
                                        TL_CORNER,
                                        TR_CORNER,
                                        BL_CORNER,
                                        BR_CORNER
                                      };

std::set<char> left_connect = {BROKEN_TRACE, HORIZONTAL_TRACE, BL_CORNER, TL_CORNER};
std::set<char> right_connect = {BROKEN_TRACE, HORIZONTAL_TRACE, BR_CORNER, TR_CORNER};
std::set<char> bottom_connect = {BROKEN_TRACE, VERTICAL_TRACE, BL_CORNER, BR_CORNER};
std::set<char> top_connect = {BROKEN_TRACE, VERTICAL_TRACE, TL_CORNER, TR_CORNER};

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

struct grid_problem_t{

  grid_t grid;
  int trace_index = 0;
  struct pos_t insertion_pos{0, 0};
  std::set<std::string> known_grids;
  std::set<struct pos_t> visited_positions;
  std::set<char> tried_traces;

};


void print_grid(grid_t&);
void get_grid(grid_t&);
bool inside(const grid_t&, const struct pos_t&);
void get_connection_status(const grid_t&, const struct pos_t&, struct connection_status_t&);
void get_gridstring(const grid_t&, std::string&);
void grid_from_gridstring(grid_t&, const std::string&, const int, const int);
bool grid_is_fully_connected(const grid_t&);
bool is_exhausted(const struct grid_problem_t&);
bool guess_additional_traces(grid_t&);
void guess_all_additional_traces(grid_t&, std::set<std::string>&);
void get_next_trace_insertion_point(const grid_t&, const struct pos_t&, struct pos_t&);
bool placement_possible(const grid_t&, const struct pos_t&, const char);
bool contains_subloop(const grid_t&);
bool is_closed_loop(const grid_t&);
void get_next_unvisited_connection(const grid_t&, const struct pos_t&, const std::set<struct pos_t>&, struct pos_t&);
bool run_along_trace(const grid_t&, const struct pos_t&, struct pos_t&, std::set<struct pos_t>&);
void get_next_pos(const grid_t&, struct pos_t&);
int n_broken_traces(const grid_t&);
int get_placements(const grid_t&, const struct pos_t&);
std::tuple<char, int> get_least_constraining_trace(const grid_t&, const struct pos_t&, const std::set<char>&);

__int128 calculate_print_time(grid_t&);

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
        return false;
      }
      if (connections_possible >= 3) return false;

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

void guess_all_additional_traces(grid_t& grid, std::set<std::string>& known_grids){

  bool change_occured = true;

  while (change_occured){

    std::string prestr;
    get_gridstring(grid, prestr);
    if (known_grids.contains(prestr)) return;
    known_grids.insert(prestr);
    change_occured = guess_additional_traces(grid);

    if (contains_subloop(grid) || is_closed_loop(grid)){
      std::string gstring;
      get_gridstring(grid, gstring);

      known_grids.insert(gstring);
      break;
    }


  }

}

void get_gridstring(const grid_t& grid, std::string& gstring){

  int gwidth = grid[0].size();
  int gheight = grid.size();

  gstring = "";

  for(int y = 0; y < gheight; y++){
    for(int x = 0; x < gwidth; x++){

      if (grid[y][x] != BROKEN_TRACE && grid[y][x] != OBSTACLE){
        struct pos_t pos {y, x};
        gstring += std::to_string(pos) + "|" + grid[y][x] + "|";
      }

    }
  }

}

void grid_from_gridstring(grid_t& grid, const std::string& gstring, const int width, const int height){

  grid.clear();

  for(int y = 0; y < height; y++){

    std::vector<char> row;

    for(int x = 0; x < width; x++){
      row.push_back(gstring[x + y * width]);
    }
    grid.push_back(row);
  }

}

bool grid_is_fully_connected(const grid_t& grid){

  for(const std::vector<char>& row : grid){
    for(const char& c : row){

      if (c == BROKEN_TRACE) return false;

    }
  }

  return true;
}

bool contains_subloop(const grid_t& grid){

  if (is_closed_loop(grid)) return false;

  const char CHECKED = 'C';
  const char UNCHECKED = 'U';

  int gwidth = grid[0].size();
  int gheight = grid.size();

  grid_t check_grid;

  int n_traces = 0;
  for(const std::vector<char>& row : grid){

    std::vector<char> check_row;

    for(const char& c : row){
      if (c == BROKEN_TRACE || c == OBSTACLE){
        check_row.push_back(CHECKED);
      }
      else{
        check_row.push_back(UNCHECKED);
      }

      if (c != OBSTACLE) n_traces++;
    }

    check_grid.push_back(check_row);

  }

  struct pos_t start_pos {-1, -1};
  struct pos_t final_pos {gwidth, gheight-1};

  struct pos_t prev = start_pos;
  bool frow = false;
  bool pos_found = false;
  for(int y = 0; y < gheight; y++){

    if (pos_found) break;
    int x = (frow ? start_pos.x : 0);
    frow = false;

    for(; x < gwidth; x++){

      if (check_grid[y][x] == UNCHECKED){
        pos_found = true;
        start_pos.x = x;
        start_pos.y = y;
        break;
      }

    }
  }

  while (start_pos != prev){

    //follow the current trace
    std::set<struct pos_t> visited_positions;

    struct pos_t last_pos = start_pos;
    struct pos_t next_pos = start_pos;

    char trace = grid[next_pos.y][next_pos.x];

    if (left_connect.contains(trace)){
      next_pos.x++;
    }
    else if (right_connect.contains(trace)){
      next_pos.x--;
    }
    else if (top_connect.contains(trace)){
      next_pos.y++;
    }
    else if (bottom_connect.contains(trace)){
      next_pos.y--;
    }

    visited_positions.insert(last_pos);
    check_grid[last_pos.y][last_pos.x] = CHECKED;

    while (!visited_positions.contains(next_pos)){

      trace = grid[next_pos.y][next_pos.x];

      if (trace == BROKEN_TRACE || trace == OBSTACLE) break;

      struct pos_t nnpos = next_pos;
      struct pos_t nlast = last_pos;

      if (left_connect.contains(trace)){
        struct pos_t npos = nnpos;
        npos.x++;

        if (npos != nlast){
          last_pos = nnpos;
          next_pos = npos;

        }
      }

      if (right_connect.contains(trace)){
        struct pos_t npos = nnpos;
        npos.x--;

        if (npos != nlast){
          last_pos = nnpos;
          next_pos = npos;

        }
      }
      if (top_connect.contains(trace)){
        struct pos_t npos = nnpos;
        npos.y++;

        if (npos != nlast){
          last_pos = nnpos;
          next_pos = npos;

        }
      }
      if (bottom_connect.contains(trace)){
        struct pos_t npos = nnpos;
        npos.y--;

        if (npos != nlast){
          last_pos = nnpos;
          next_pos = npos;

        }
      }

      visited_positions.insert(last_pos);
      check_grid[last_pos.y][last_pos.x] = CHECKED;

    }

    if (visited_positions.contains(next_pos)) return true;

    prev = start_pos;
    frow = true;
    pos_found = false;
    for(int y = 0; y < gheight; y++){

      if (pos_found) break;
      int x = (frow ? start_pos.x : 0);
      frow = false;

      for(; x < gwidth; x++){

        if (check_grid[y][x] == UNCHECKED){
          pos_found = true;
          start_pos.x = x;
          start_pos.y = y;
          break;
        }

      }
    }


  }
  return false;
}

bool is_closed_loop(const grid_t& grid){

  int gwidth = grid[0].size();
  int gheight = grid.size();
  int full_gridsize = gwidth * gheight;

  std::set<struct pos_t> visited_positions;

  int n_traces = 0;

  for(const std::vector<char>& row : grid)
    for(const char& c : row)
      if (c != OBSTACLE) n_traces++;


  struct pos_t cpos {0, 0};

  int skipped_tiles = 0;

  while (skipped_tiles < full_gridsize){

    char trace = grid[cpos.y][cpos.x];

    if (trace == BROKEN_TRACE) return false;
    if (trace != OBSTACLE) break;

    skipped_tiles++;
    cpos.x++;

    if ((cpos.x % gwidth) == 0){
      cpos.x = 0;
      cpos.y++;
    }

  }

  if (skipped_tiles >= full_gridsize) return true;

  struct pos_t last_pos = cpos;
  struct pos_t next_pos = cpos;

  char trace = grid[cpos.y][cpos.x];
  if (left_connect.contains(trace)){
    next_pos.x++;
  }
  else if (right_connect.contains(trace)){
    next_pos.x--;
  }
  else if (top_connect.contains(trace)){
    next_pos.y++;
  }
  else if (bottom_connect.contains(trace)){
    next_pos.y--;
  }

  if (!inside(grid, next_pos)) return false;

  visited_positions.insert(cpos);

  while (!visited_positions.contains(next_pos)){

    trace = grid[next_pos.y][next_pos.x];

    if (trace == BROKEN_TRACE || trace == OBSTACLE) return false;
    //getting next pos

    struct pos_t nnpos = next_pos;
    struct pos_t nlast = last_pos;

    if (left_connect.contains(trace)){
      struct pos_t npos = nnpos;
      npos.x++;

      if (npos != nlast){
        last_pos = nnpos;
        next_pos = npos;

      }
    }

    if (right_connect.contains(trace)){
      struct pos_t npos = nnpos;
      npos.x--;

      if (npos != nlast){
        last_pos = nnpos;
        next_pos = npos;

      }
    }
    if (top_connect.contains(trace)){
      struct pos_t npos = nnpos;
      npos.y++;

      if (npos != nlast){
        last_pos = nnpos;
        next_pos = npos;

      }
    }
    if (bottom_connect.contains(trace)){
      struct pos_t npos = nnpos;
      npos.y--;

      if (npos != nlast){
        last_pos = nnpos;
        next_pos = npos;

      }
    }

    if (!inside(grid, next_pos)) return false;

    visited_positions.insert(last_pos);

  }

  return (visited_positions.size() == n_traces);
}


bool is_exhausted(const struct grid_problem_t& gp){
  return (gp.trace_index >= valid_traces.size());
}

__int128 calculate_print_time(grid_t& grid){

  int gwidth = grid[0].size();
  int gheight = grid.size();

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

std::tuple<char, int> get_least_constraining_trace(const grid_t& grid, const struct pos_t& pos,
                                                    const std::set<char>& tried_traces){

  char ctrace = grid[pos.y][pos.x];
  if (ctrace != BROKEN_TRACE) return std::make_tuple('0', -1);

  int least_constraints = valid_traces.size() * 4 + 1;
  char least_trace = '0';

  std::vector<struct pos_t> offsets = {
                                          {-1, 0},
                                          {0, 1},
                                          {1, 0},
                                          {0, -1}
                                          };

  for (const char& tried_trace : valid_traces){

    if (!placement_possible(grid, pos, tried_trace) || tried_traces.contains(tried_trace)) continue;

    int possibilities = 0;

    for(const struct pos_t& off : offsets){

      struct pos_t P {pos.x + off.x, pos.y + off.y};

      if (!inside(grid, P)) continue;

      for(const char& c : valid_traces){

        if (placement_possible(grid, P, c)) possibilities++;

      }

    }

    if (possibilities < least_constraints){
      least_constraints = possibilities;
      least_trace = tried_trace;
    }

  }

  return std::make_tuple(least_trace, least_constraints);
}

int get_placements(const grid_t& grid, const struct pos_t& pos){

  int placements = 0;

  char trace = grid[pos.y][pos.x];
  if (trace != BROKEN_TRACE) return -1;

  for(const char& c : valid_traces){
    if (placement_possible(grid, pos, c)) placements++;
  }
  return placements;
}

void get_next_pos(const grid_t& grid, struct pos_t& pos){

  int gwidth = grid[0].size();
  int gheight = grid.size();

  int minimum_possible_traces = valid_traces.size() + 1;
  int least_constraints = valid_traces.size() * 4 + 1;

  pos.x = -1;
  pos.y = -1;

  for(int y = 0; y < gheight; y++){
    for(int x = 0; x < gwidth; x++){

      char trace = grid[y][x];

      if (trace != BROKEN_TRACE) continue;

      int counted_traces = 0;
      struct pos_t cpos {x, y};

      counted_traces = get_placements(grid, cpos);
      std::set<char> sl;
      std::tuple<char, int> least_trace_tuple = get_least_constraining_trace(grid, cpos, sl);

      if (counted_traces < minimum_possible_traces){
        pos.x = x;
        pos.y = y;

        minimum_possible_traces = counted_traces;
        least_constraints = std::get<1>(least_trace_tuple);
      }
      else if (counted_traces == minimum_possible_traces){

        if (std::get<1>(least_trace_tuple) < least_constraints){

          pos.x = x;
          pos.y = y;

          minimum_possible_traces = counted_traces;
          least_constraints = std::get<1>(least_trace_tuple);

        }

      }

    }
  }

}

void get_next_unvisited_connection(
                                    const grid_t& grid,
                                    const struct pos_t& last_pos,
                                    const std::set<struct pos_t>& visited_positions,
                                    struct pos_t& next_pos
                                  ){

    next_pos.x = -1;
    next_pos.y = -1;
    char trace = grid[last_pos.y][last_pos.x];

    if (trace == BROKEN_TRACE || trace == OBSTACLE){
      return;
    }

    struct pos_t tpos;

    if (left_connect.contains(trace)){
      tpos.x = last_pos.x + 1;
      tpos.y = last_pos.y;

      if (!inside(grid, tpos)) return;

      if (!visited_positions.contains(tpos)){
        next_pos = tpos;
        return;
      }
    }
    if (right_connect.contains(trace)){
      tpos.x = last_pos.x - 1;
      tpos.y = last_pos.y;

      if (!inside(grid, tpos)) return;

      if (!visited_positions.contains(tpos)){
        next_pos = tpos;
        return;
      }
    }
    if (top_connect.contains(trace)){
      tpos.x = last_pos.x;
      tpos.y = last_pos.y + 1;

      if (!inside(grid, tpos)) return;

      if (!visited_positions.contains(tpos)){
        next_pos = tpos;
        return;
      }
    }
    if (bottom_connect.contains(trace)){
      tpos.x = last_pos.x;
      tpos.y = last_pos.y - 1;

      if (!inside(grid, tpos)) return;

      if (!visited_positions.contains(tpos)){
        next_pos = tpos;
        return;
      }
    }

    if (!inside(grid, next_pos)){
      next_pos.x = -1;
      next_pos.y = -1;
      return;
    }
    char ntrace = grid[next_pos.y][next_pos.x];
    if (ntrace == OBSTACLE){
      next_pos.x = -1;
      next_pos.y = -1;
    }

}

bool run_along_trace(
                      const grid_t& grid,
                      const struct pos_t& start_pos,
                      struct pos_t& end_pos,
                      std::set<struct pos_t>& visited_positions
                    ){

  //returns false if no further movement possible from end pos, or if we ran in a loop

  int gwidth = grid[0].size();
  int gheight = grid.size();

  struct pos_t last_pos = start_pos;
  end_pos = start_pos;

  if (is_closed_loop(grid)) return true;

  char trace = grid[start_pos.y][start_pos.x];
  if (trace == BROKEN_TRACE || trace == OBSTACLE) return false;

  get_next_unvisited_connection(grid, last_pos, visited_positions, end_pos);

  if (end_pos.x == -1){
    end_pos = start_pos;
    return false;
  }

  visited_positions.insert(start_pos);
  char ntrace = grid[end_pos.y][end_pos.x];

  while (!visited_positions.contains(end_pos) && ntrace != BROKEN_TRACE){

    visited_positions.insert(last_pos);

    last_pos = end_pos;
    get_next_unvisited_connection(grid, last_pos, visited_positions, end_pos);

    if (end_pos.x == -1) return false;

    ntrace = grid[end_pos.y][end_pos.x];

  }

  if (visited_positions.contains(end_pos)) return false;
  return true;
}

void get_next_trace_insertion_point(const grid_t& grid, const struct pos_t& start_pos, struct pos_t& pos){

  int gwidth = grid[0].size();
  int gheight = grid.size();

  int ctile = start_pos.x + gwidth * start_pos.y;
  int max_tile = gwidth * gheight;

  for(; ctile < max_tile; ctile++){

    int y = ctile / gwidth;
    int x = ctile % gwidth;

    char trace = grid[y][x];

    if (trace == BROKEN_TRACE){
      pos.x = x;
      pos.y = y;
      return;
    }

  }

  //not found:
  pos.x = -1;
  pos.y = -1;

}

bool placement_possible(const grid_t& grid, const struct pos_t& pos, const char trace){

  if (!inside(grid, pos)) return false;

  std::vector<struct pos_t> LRBT = {
                                      {pos.x - 1, pos.y},
                                      {pos.x + 1, pos.y},
                                      {pos.x, pos.y + 1},
                                      {pos.x, pos.y - 1}
                                    };
  std::vector<char> LRBT_CHARS;

  for(const struct pos_t& p : LRBT){
    if (!inside(grid, p)) LRBT_CHARS.push_back('0');
    else LRBT_CHARS.push_back(grid[p.y][p.x]);
  }

  bool L = false, R = false, B = false, T = false;
  char LC = LRBT_CHARS[0], RC = LRBT_CHARS[1], BC = LRBT_CHARS[2], TC = LRBT_CHARS[3];

  switch (trace){

    case HORIZONTAL_TRACE: L = true; R = true; break;
    case VERTICAL_TRACE: T = true; B = true; break;
    case TL_CORNER: R = true; B = true; break;
    case TR_CORNER: L = true; B = true; break;
    case BL_CORNER: R = true; T = true; break;
    case BR_CORNER: L = true; T = true; break;
    default: return false;

  }

  if (L){
    if (LC == '0' || !left_connect.contains(LC)){
      return false;
    }
  }

  if (R){
    if (RC == '0' || !right_connect.contains(RC)){
      return false;
    }
  }

  if (T){
    if (TC == '0' || !top_connect.contains(TC)){
      return false;
    }
  }

  if (B){
    if (BC == '0' || !bottom_connect.contains(BC)){
      return false;
    }
  }


  return true;

}

int n_broken_traces(const grid_t& grid){

  int n = 0;

  for(const std::vector<char>& row : grid)
    for(const char& c : row)
      if (c == BROKEN_TRACE) n++;

    return n;
}

__int128 solve(){

  grid_t grid;
  get_grid(grid);

  int gwidth = grid[0].size();
  int gheight = grid.size();

  print_grid(grid);
  std::cout << "\n\n" << is_closed_loop(grid) << "\n\n";

  bool solved = false;
  std::stack<struct grid_problem_t> decision_points;

  struct grid_problem_t initial_problem;

  initial_problem.trace_index = 0;
  initial_problem.grid = grid;

  get_next_pos(grid, initial_problem.insertion_pos);
  decision_points.push(initial_problem);

  unsigned long long int nth_placement = 0ULL;
  unsigned long long int depth = 0ULL;

  int n_traces = 0;

  for(const std::vector<char>& row : grid)
    for (const char& c : row)
      if (c == BROKEN_TRACE) n_traces++;

  std::set<std::string> known_grids;

  while (decision_points.size() > 0){

    struct grid_problem_t& P = decision_points.top();

    if (is_exhausted(P)){
      depth--;
      decision_points.pop();
      continue;
    }

    grid_t new_grid = P.grid;

    char trace;
    std::tuple<char, int> ltrace_tup = get_least_constraining_trace(new_grid, P.insertion_pos, P.tried_traces);

    trace = std::get<0>(ltrace_tup);

    if (trace == '0'){
      //no possible solution
      decision_points.pop();
      depth--;
      continue;
    }

    std::cout << "PLACEMENT: " << nth_placement++ << ", BROKEN TRACES LEFT: " << n_broken_traces(new_grid) << "\n";

    P.trace_index++;
    P.tried_traces.insert(trace);

    new_grid[P.insertion_pos.y][P.insertion_pos.x] = trace;

    guess_all_additional_traces(new_grid, known_grids);

    if (grid_is_fully_connected(new_grid)){

      print_grid(new_grid);
      std::cout << "\n\n";

      if (!is_closed_loop(new_grid)) continue;

      grid = new_grid;
      solved = true;
      break;
    }

    if (contains_subloop(new_grid)) continue;

    struct grid_problem_t new_problem;

    //P.start pos has a valid trace, so we can take the start pos
    new_problem.visited_positions = P.visited_positions;

    get_next_pos(new_grid, new_problem.insertion_pos);

    if (new_problem.insertion_pos.x == -1){
      continue;
    }

    new_problem.grid = std::move(new_grid);
    new_problem.trace_index = 0;

    decision_points.push(new_problem);
    depth++;


  }

  print_grid(grid);
  std::cout << "\n\n" << is_closed_loop(grid) << "\n\n";

  return calculate_print_time(grid);
}
