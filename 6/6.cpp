#include <iostream>
#include <string>
#include <vector>
#include <tuple>
#include <set>
#include <map>

typedef unsigned long long int ull;
typedef long long int ll;
typedef std::map<ull, std::set<ull>> grid_t;

const char DIVIDER = '-';
const char NUMBER_DIVIDER = ',';

struct point_t{
  ll x = 0LL;
  ll y = 0LL;

  bool operator<(const struct point_t& other) const{
      if (x != other.x) return x < other.x;
      else return y < other.y;
  }

};

std::tuple<ull, std::string> next_number(std::string&);
void add_outer_vertices_to_set(grid_t&, std::set<ull>&);

void remove_id_from_grid(grid_t&, ull);
bool is_on_outer_edge(grid_t&, ull);
void get_outer_ring_in_order(grid_t&, std::vector<ull>&);
void get_outer_ring_in_order(grid_t&, std::vector<ull>&, ull);

void get_grid(grid_t&);
ull get_corner(grid_t&);
ull solve();
ull solve2();
void print_grid(grid_t&);

int main(int argc, char** argv){

  ull solution = solve2();
  std::cout << solution << "\n";

  return 0;
}

void print_grid(grid_t& grid){

  for (auto P : grid){

    std::cout << P.first << ": [ ";
    for(ull n : P.second){
        std::cout << n << " ";
    }
    std::cout << "]\n";
  }

}

std::tuple<ull, std::string> next_number(std::string& line){

  std::tuple<ull, std::string> number_with_substr;

  std::string number = "";
  int stop_index = -1;

  for(int i = 0; i < line.size(); i++){

      char c = line[i];
      if (c == DIVIDER || c == NUMBER_DIVIDER){
          stop_index = i;
          break;
      }
      else{
          number += c;
      }

  }

  ull num = std::stoull(number);
  std::string new_str;

  if (stop_index == -1) new_str = "";
  else{
      new_str = line.substr(stop_index+1, line.size() - (stop_index + 1));
  }

  std::get<0>(number_with_substr) = num;
  std::get<1>(number_with_substr) = new_str;

  return number_with_substr;

}

void get_grid(grid_t& grid){

    std::string line;
    while (std::getline(std::cin, line)){

        std::string nstr;
        ull f_n = 0ULL;
        std::tuple<ull, std::string> id_t = next_number(line);

        f_n = std::get<0>(id_t);
        nstr = std::get<1>(id_t);

        if (!grid.contains(f_n)){
            std::set<ull> conn;
            grid[f_n] = conn;
        }

        while (nstr != ""){

          ull new_number;
          std::tuple<ull, std::string> id_t = next_number(nstr);

          new_number = std::get<0>(id_t);
          nstr = std::get<1>(id_t);

          if (!grid.contains(new_number)){
              std::set<ull> conn;
              grid[new_number] = conn;
          }

          grid[f_n].insert(new_number);
          grid[new_number].insert(f_n);


        }
    }

}

void add_outer_vertices_to_set(grid_t& grid, std::set<ull>& searched_vertices){

  for(auto p : grid){
      if (p.second.size() < 4) searched_vertices.insert(p.first);
  }

}

ull solve(){

  grid_t grid;
  get_grid(grid);

  if (grid.size() == 1){
      return grid.begin()->first;
  }

  std::set<ull> searched_vertices;
  add_outer_vertices_to_set(grid, searched_vertices);

  std::set<ull> last_layer_searched(searched_vertices);

  ull middle_id = 0;
  bool middle_found = false;

  while (!middle_found){

    //get the next wave
    std::set<ull> next_layer;

    for (ull id : last_layer_searched){

        std::set<ull> connections = grid[id];
        for(ull conn : connections){
            if (!searched_vertices.contains(conn)){
                next_layer.insert(conn);
                middle_id = conn;
            }
        }
    }


    //if the next layer only has size one, its the middle
    if (next_layer.size() == 1) {
        middle_found = true;
        break;
    }
    else{
        //add to searched indices
        for(ull id : next_layer){
          searched_vertices.insert(id);
        }
        last_layer_searched = next_layer;
    }

  }

  return middle_id;
}

ull get_corner(grid_t& grid){

  for (auto p : grid){
      if (p.second.size() == 2) return p.first;
  }

  return 0ULL;
}

void remove_id_from_grid(grid_t& grid, ull id){

  for (ull cid : grid[id]){
    grid[cid].erase(grid[cid].find(id));
  }
  grid.erase(grid.find(id));

}

bool is_on_outer_edge(grid_t& grid, ull id){
  return (grid[id].size() < 4);
}
void get_outer_ring_in_order(grid_t& grid, std::vector<ull>& ids_in_order){
  get_outer_ring_in_order(grid, ids_in_order, get_corner(grid));
}

void get_outer_ring_in_order(grid_t& grid, std::vector<ull>& ids_in_order, ull starting_corner){

  ull corner_id = starting_corner;
  if (grid[corner_id].size() == 0){
    ids_in_order.push_back(corner_id);
    return;
  }
  ull next_id = *(grid[corner_id].begin());

  ids_in_order.push_back(corner_id);
  ids_in_order.push_back(next_id);

  std::set<ull> found_ids = {corner_id, next_id};

  while (true){

      ull fid;

      std::set<ull>& conns = grid[next_id];
      for (ull conn : conns){
          if (is_on_outer_edge(grid, conn) && !found_ids.contains(conn)){
            fid = conn;
            break;
          }
      }
      if (fid == next_id) break;
      else{
        next_id = fid;
        ids_in_order.push_back(next_id);
        found_ids.insert(next_id);
      }
  }
}


ull solve2(){

  grid_t grid;
  get_grid(grid);

  std::map<ull, struct point_t> id_to_coord;
  std::map<struct point_t, ull> coord_to_id;

  bool all_vertices_mapped = false;
  struct point_t starting_pos {0LL, 0LL};
  ull starting_corner = get_corner(grid);

  while (!all_vertices_mapped){

      std::vector<ull> outer_ring;
      get_outer_ring_in_order(grid, outer_ring, starting_corner);

      struct point_t pos{starting_pos.x, starting_pos.y};

      if (outer_ring.size() == 1){
        id_to_coord[outer_ring[0]] = {pos.x, pos.y};
        coord_to_id[{pos.x, pos.y}] = outer_ring[0];
        all_vertices_mapped = true;
        break;
      }

      int run_d = outer_ring.size() / 4;
      int or_index = 0;

      for(int i = 0; i < run_d; i++){
          id_to_coord[outer_ring[or_index]] = {pos.x, pos.y};
          coord_to_id[{pos.x, pos.y}] = outer_ring[or_index];

          or_index += 1;
          pos.x += 1;
      }
      for(int i = 0; i < run_d; i++){
          id_to_coord[outer_ring[or_index]] = {pos.x, pos.y};
          coord_to_id[{pos.x, pos.y}] = outer_ring[or_index];

          or_index += 1;
          pos.y += 1;
      }
      for(int i = 0; i < run_d; i++){
          id_to_coord[outer_ring[or_index]] = {pos.x, pos.y};
          coord_to_id[{pos.x, pos.y}] = outer_ring[or_index];

          or_index += 1;
          pos.x -= 1;
      }
      for(int i = 0; i < run_d; i++){
          id_to_coord[outer_ring[or_index]] = {pos.x, pos.y};
          coord_to_id[{pos.x, pos.y}] = outer_ring[or_index];

          or_index += 1;
          pos.y -= 1;
      }

      //now remove get the next corner, then remove all vertices.
      ull c1, c2;
      c1 = (*grid[starting_corner].begin());
      c2 = (*(std::next(grid[starting_corner].begin())));

      for (ull id : grid[c1]){
          if (grid[c2].contains(id) && id != starting_corner){
              starting_corner = id;
              break;
          }
      }

      for(ull id : outer_ring){
        remove_id_from_grid(grid, id);
      }

      //set the starting pos
      starting_pos.x += 1;
      starting_pos.y += 1;
  }

  for (auto p : id_to_coord){

      std::cout << p.first << " : (" << p.second.x << ", " << p.second.y << ")\n";
  }


  return 0ULL;
}
