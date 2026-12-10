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

void get_outer_ring(
                    grid_t& grid,
                    struct point_t& start_pos,
                    ull start_corner,
                    ull next_vertex,
                    std::map<ull, struct point_t>& id_to_coord,
                    std::map<struct point_t, ull>& coord_to_id,
                    std::vector<ull>& ids_in_order
                  );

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

void get_outer_ring(
                    grid_t& grid,
                    struct point_t& start_pos,
                    ull start_corner,
                    ull next_vertex,
                    std::map<ull, struct point_t>& id_to_coord,
                    std::map<struct point_t, ull>& coord_to_id,
                    std::vector<ull>& ids_in_order
                  ){

      ull last_vertex = start_corner;

      ids_in_order.push_back(start_corner);

      while (next_vertex != start_corner){

          for (ull id : grid[next_vertex]){
              if (is_on_outer_edge(grid, id) && id != last_vertex){
                last_vertex = next_vertex;
                next_vertex = id;
                ids_in_order.push_back(last_vertex);
                break;
              }
          }

      }

      int corner_div = ids_in_order.size() / 4;

      std::vector<struct point_t> adds = {
                                            {1LL, 0LL},
                                            {0LL, 1LL},
                                            {-1LL, 0LL},
                                            {0LL, -1LL}
                                          };

      int add_index = 0;

      struct point_t cpos {start_pos.x, start_pos.y};

      for (int i = 0; i < ids_in_order.size(); i++){

          coord_to_id[{cpos.x, cpos.y}] = ids_in_order[i];
          id_to_coord[ids_in_order[i]] = {cpos.x, cpos.y};

          if (i != 0 && i % corner_div == 0) add_index++;

          struct point_t* ref = &adds[add_index];

          cpos.x += ref->x;
          cpos.y += ref->y;

      }


}

ull solve2(){

  grid_t grid;
  get_grid(grid);

  std::map<ull, struct point_t> id_to_coord;
  std::map<struct point_t, ull> coord_to_id;

  struct point_t startpos {0LL, 0LL};

  ull start_corner = get_corner(grid);
  ull next_vertex = *(grid[start_corner].begin()); //random

  while (grid.size() > 1){

    std::vector<ull> ids_in_order;

    get_outer_ring(
        grid,
        startpos,
        start_corner,
        next_vertex,
        id_to_coord,
        coord_to_id,
        ids_in_order
    );

    startpos.x += 1LL;
    startpos.y += 1LL;

    ull _start_corner;
    ull _next_vertex;

    for(ull id : grid[next_vertex]){
      if (!is_on_outer_edge(grid, id)){
        _start_corner = id;
        break;
      }
    }

    ull third_vertex = ids_in_order[2];

    //has to be connected to _start_corner and third vertex
    for (ull id : grid[third_vertex]){
      if (grid[id].contains(_start_corner) && id != next_vertex){
        _next_vertex = id;
        break;
      }
    }

    start_corner = _start_corner;
    next_vertex = _next_vertex;

    //removing all
    for (ull id : ids_in_order){
      remove_id_from_grid(grid, id);
    }

  }

  ull last_id = (grid.begin()->first);

  coord_to_id[{startpos.x, startpos.y}] = last_id;
  id_to_coord[last_id] = {startpos.x, startpos.y};

  //now we reformat
  struct point_t g1, g2, g3, r1, r2, r3;

  g1 = id_to_coord[1ULL];
  g2 = id_to_coord[2ULL];
  g3 = id_to_coord[3ULL];

  r1 = {47LL, 30LL};
  r2 = {29LL, 59LL};
  r3 = {56LL, 35LL};

  struct point_t g12, g13, g23, r12, r13, r23;

  g12 = {g2.x - g1.x, g2.y - g1.y};
  g13 = {g3.x - g1.x, g3.y - g1.y};
  g23 = {g3.x - g2.x, g3.y - g2.y};

  r12 = {r2.x - r1.x, r2.y - r1.y};
  r13 = {r3.x - r1.x, r3.y - r1.y};
  r23 = {r3.x - r2.x, r3.y - r2.y};


  std::vector<struct point_t*> _G = {&g1, &g2, &g3};
  std::vector<struct point_t*> _R = {&r1, &r2, &r3};

  std::vector<struct point_t*> G {&g12, &g13, &g23};
  std::vector<struct point_t*> R {&r12, &r13, &r23};

  for (int i = 0; i < 3; i++){
      struct point_t* p1 = _G[i];
      struct point_t* p2 = _R[i];

      std::cout << p1->x << "," << p1->y << " | " << p2->x << "," << p2->y << "\n";
  }

  std::cout << "\n____________\n";

  for (int i = 0; i < 3; i++){
      struct point_t* p1 = G[i];
      struct point_t* p2 = R[i];

      std::cout << p1->x << "," << p1->y << " | " << p2->x << "," << p2->y << "\n";
  }

  bool flipped = false;

  for (int i = 0; i < 3; i++){

    struct point_t* p1 = G[i];
    struct point_t* p2 = R[i];

    if (std::abs(p1->x) == std::abs(p1->y)) continue;

    if (std::abs(p1->x) == std::abs(p2->y) && std::abs(p1->y) == std::abs(p2->x)){
      flipped = true;
      break;
    }
  }

    if (flipped){

      for(int i = 0; i < 3; i++){
        struct point_t* ref = G[i];

        ll save = ref->x;
        ref->x = ref->y;
        ref->y = save;
      }

    }

    ll xmul = 1LL;
    ll ymul = 1LL;

    if (g12.x * r12.x < 0LL) xmul = -1LL;
    if (g12.y * r12.y < 0LL) ymul = -1LL;

    for(int i = 0; i < 3; i++){
      struct point_t* ref = G[i];

      ref->x *= xmul;
      ref->y *= ymul;
    }


  struct point_t P = id_to_coord[2026ULL];

  std::cout << "2026: " << P.x << "," << P.y << "\n";

  return 0ULL;
}
