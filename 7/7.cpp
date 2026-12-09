#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <stack>
#include <utility>

const char WHITESPACE = ' ';
const char DIRECT_COORDINATES_START = 'a';
const char BETWEEN_COORDINATES_START = 'b';
const char NUMBER_DIVIDER = ',';
const char PLUS = '+';
const char MINUS = '-';
const std::string SHOVEL = "SHOVEL";
const std::string X = "X";

struct location_t;

typedef long long int ll;
typedef std::map<std::string, struct location_t> shovel_map_t;

struct location_t{

  enum location_type_t{
      DIRECT_COORDINATES,
      OFFSET,
      BETWEEN,
      UNDEFINED
  };

  std::string name;
  enum location_type_t location_type;

  ll x;
  ll y;

  std::string location_ref_1; // reference to the next location if needed.
  std::string location_ref_2; //reference to the second location if needed.

};

struct pos_t{
  ll x = 0LL;
  ll y = 0LL;
};

struct direct_connection_t{

  std::string from = "";
  std::string to = "";

  ll x_off = 0LL;
  ll y_off = 0LL;

  bool operator<(const struct direct_connection_t& other) const{

    if (from < other.from) return true;
    else if (from > other.from) return false;
    if (to < other.to) return true;
    else if (to > other.to) return false;

    return false;
  }

};

struct between_connection_t{

  std::string left = "";
  std::string middle = "";
  std::string right = "";

  bool operator<(const struct between_connection_t& other) const{
    if (left < other.left) return true;
    else if (left > other.left) return false;
    if (middle < other.middle) return true;
    else if (middle > other.middle) return false;
    if (right < other.right) return true;
    else if (right > other.right) return false;

    return false;
  }

};

struct connection_t{

  bool direct_connection_active = true;
  struct direct_connection_t direct_connection;
  struct between_connection_t between_connection;

  bool operator<(const struct connection_t& other) const{
    if (direct_connection_active && other.direct_connection_active){
      return (direct_connection < other.direct_connection);
    }
    else if (!direct_connection_active && !other.direct_connection_active){
      return (between_connection < other.between_connection);
    }
    else if (direct_connection_active && !other.direct_connection_active){
      return true;
    }
    else{
      return false;
    }
  }

};

void move_after_next_whitespace(std::string&, int&);
void numbers_from_text(std::string&, int&, ll&, ll&);
void get_shovel_map(shovel_map_t&);
void get_positions_and_connections(shovel_map_t&, std::map<std::string, struct pos_t>&, std::vector<struct connection_t>&);
std::string solve();
std::string solve2();

int main(int argc, char** argv){

  std::cout << solve2() << "\n";

  return 0;
}

void move_after_next_whitespace(std::string& line, int& line_index, std::string& covered_text){
  while (line[line_index] != WHITESPACE && line_index < line.size()){
    covered_text += line[line_index];
    line_index++;
  }
  line_index++;
}

void numbers_from_text(std::string& line, int& line_index, ll& x, ll& y){

  std::string n1, n2;
  char sign1 = ' ', sign2 = ' ';

  if (line[line_index] == PLUS || line[line_index] == MINUS){
    sign1 = line[line_index];
    line_index++;
  }
  while (line[line_index] != NUMBER_DIVIDER){
      n1 += line[line_index];
      line_index++;
  }
  line_index++;

  if (line[line_index] == PLUS || line[line_index] == MINUS){
    sign2 = line[line_index];
    line_index++;
  }
  while (line[line_index] != WHITESPACE && line_index < line.size()){
      n2 += line[line_index];
      line_index++;
  }
  line_index++;

  x = std::stoll(n1);
  y = std::stoll(n2);

  if (sign1 == MINUS) x = -x;
  if (sign2 == MINUS) y = -y;
}

void get_shovel_map(shovel_map_t& smap){

  std::string line;
  while (std::getline(std::cin, line)){

    int line_index = 0;
    std::string burn;

    struct location_t location;
    std::string name;

    //name
    move_after_next_whitespace(line, line_index, name);
    //is
    move_after_next_whitespace(line, line_index, burn);

    //DIRECT_COORDINATES
    if (line[line_index] == DIRECT_COORDINATES_START){

      //at
      move_after_next_whitespace(line, line_index, burn);

      ll x, y;
      numbers_from_text(line, line_index, x, y);

      location.name = name;
      location.location_type = location_t::location_type_t::DIRECT_COORDINATES;
      location.x = x;
      location.y = y;
    }
    //between coordinates
    else if (line[line_index] == BETWEEN_COORDINATES_START){

      //between
      move_after_next_whitespace(line, line_index, burn);

      std::string ref1, ref2;

      move_after_next_whitespace(line, line_index, ref1);
      move_after_next_whitespace(line, line_index, burn);
      move_after_next_whitespace(line, line_index, ref2);

      location.name = name;
      location.location_type = location_t::location_type_t::BETWEEN;
      location.location_ref_1 = ref1;
      location.location_ref_2 = ref2;

    }
    else{

      //numbers
      ll x, y;
      std::string ref;

      numbers_from_text(line, line_index, x, y);
      //from
      move_after_next_whitespace(line, line_index, burn);
      move_after_next_whitespace(line, line_index, ref);

      location.name = name;
      location.location_type = location_t::location_type_t::OFFSET;
      location.location_ref_1 = ref;
      location.x = x;
      location.y = y;


    }

    smap[location.name] = location;

  }

}

void get_shovel_map_v(std::vector<struct location_t>& smap){

  std::string line;
  while (std::getline(std::cin, line)){

    int line_index = 0;
    std::string burn;

    struct location_t location;
    std::string name;

    //name
    move_after_next_whitespace(line, line_index, name);
    //is
    move_after_next_whitespace(line, line_index, burn);

    //DIRECT_COORDINATES
    if (line[line_index] == DIRECT_COORDINATES_START){

      //at
      move_after_next_whitespace(line, line_index, burn);

      ll x, y;
      numbers_from_text(line, line_index, x, y);

      location.name = name;
      location.location_type = location_t::location_type_t::DIRECT_COORDINATES;
      location.x = x;
      location.y = y;
    }
    //between coordinates
    else if (line[line_index] == BETWEEN_COORDINATES_START){

      //between
      move_after_next_whitespace(line, line_index, burn);

      std::string ref1, ref2;

      move_after_next_whitespace(line, line_index, ref1);
      move_after_next_whitespace(line, line_index, burn);
      move_after_next_whitespace(line, line_index, ref2);

      location.name = name;
      location.location_type = location_t::location_type_t::BETWEEN;
      location.location_ref_1 = ref1;
      location.location_ref_2 = ref2;

    }
    else{

      //numbers
      ll x, y;
      std::string ref;

      numbers_from_text(line, line_index, x, y);
      //from
      move_after_next_whitespace(line, line_index, burn);
      move_after_next_whitespace(line, line_index, ref);

      location.name = name;
      location.location_type = location_t::location_type_t::OFFSET;
      location.location_ref_1 = ref;
      location.x = x;
      location.y = y;


    }

    smap.push_back(location);

  }

}

bool is_resolved(struct location_t* loc){
  return (loc->location_type == location_t::location_type_t::DIRECT_COORDINATES);
}

std::string solve(){

  shovel_map_t smap;
  get_shovel_map(smap);

  std::stack<struct location_t*> resolve_stack;
  resolve_stack.push(&smap[SHOVEL]);

  while (resolve_stack.size() > 0){

      struct location_t* loc = resolve_stack.top();

      //checking if the location is resolved
      if (is_resolved(loc)){
          resolve_stack.pop();
          continue;
      }
      else if (loc->location_type == location_t::location_type_t::BETWEEN){

          struct location_t* ref1 = &smap[loc->location_ref_1];
          struct location_t* ref2 = &smap[loc->location_ref_2];

          if (is_resolved(ref1) && is_resolved(ref2)){
              loc->x = (ref1->x + ref2->x) >> 1;
              loc->y = (ref1->y + ref2->y) >> 1;
              loc->location_ref_1 = "";
              loc->location_ref_2 = "";
              loc->location_type = location_t::location_type_t::DIRECT_COORDINATES;
              resolve_stack.pop();
          }
          else{
              if (!is_resolved(ref1)){
                resolve_stack.push(ref1);
              }
              if (!is_resolved(ref2)){
                resolve_stack.push(ref2);
              }
          }
      }
      else if (loc->location_type == location_t::location_type_t::OFFSET){

        struct location_t* ref1 = &smap[loc->location_ref_1];

        if (is_resolved(ref1)){
            loc->x = (ref1->x + loc->x);
            loc->y = (ref1->y + loc->y);
            loc->location_ref_1 = "";
            loc->location_type = location_t::location_type_t::DIRECT_COORDINATES;
            resolve_stack.pop();
        }
        else{
            if (!is_resolved(ref1)){
              resolve_stack.push(ref1);
            }
        }

      }

  }

  struct location_t* shovel = &smap[SHOVEL];

  std::string back;
  back += std::to_string(shovel->x);
  back += ",";
  back += std::to_string(shovel->y);

  return back;
}

void generate_new_between_connections(std::map<std::string, struct pos_t>& positions, std::map<std::string, std::set<struct connection_t>>& knowledge){


  bool change_ocurred = true;
  while (change_ocurred){

    std::map<std::string, std::set<struct connection_t>> to_insert;

    change_ocurred = false;
    for (const auto& k1 : knowledge){

      const std::string& n1 = k1.first;
      const std::set<struct connection_t>& s1 = k1.second;

      const struct pos_t& rp1 = positions[n1];

      for (const auto& k2 : knowledge){

        const std::string& n2 = k2.first;
        const std::set<struct connection_t>& s2 = k2.second;

        const struct pos_t& rp2 = positions[n2];

        if (n1 == n2) continue;


        for (const struct connection_t& c1 : s1){
          for(const struct connection_t& c2 : s2){

              //checking, if both are direct connections, pointing exactly
              //to the left and right of another point, a new between connection is possible

              if (c1.direct_connection_active && c2.direct_connection_active){

                const struct direct_connection_t& d1 = c1.direct_connection;
                const struct direct_connection_t& d2 = c2.direct_connection;

                //now, if we find connections on opposite sides, add a between connection
                if (
                    (d1.to == d2.from)
                    && (d1.x_off == d2.x_off && d1.y_off == d2.y_off)
                  ){
                    //between connection found
                    struct connection_t nc1;
                    struct connection_t nc2;
                    nc1.direct_connection_active = false;
                    nc2.direct_connection_active = false;

                    struct between_connection_t bc_lr, bc_rl;

                    bc_lr.left = d1.from;
                    bc_lr.middle = d1.to;
                    bc_lr.right = d2.to;

                    bc_rl.left = d2.to;
                    bc_rl.middle = d1.to;
                    bc_rl.right = d1.from;

                    nc1.between_connection = bc_lr;
                    nc2.between_connection = bc_rl;

                    if (!to_insert.contains(d1.from)){
                      std::set<struct connection_t> s;
                      to_insert[d1.from] = s;
                    }
                    if (!to_insert.contains(d1.to)){
                      std::set<struct connection_t> s;
                      to_insert[d1.to] = s;
                    }
                    if (!to_insert.contains(d2.to)){
                      std::set<struct connection_t> s;
                      to_insert[d2.to] = s;
                    }

                    to_insert[d1.from].insert(nc1);
                    to_insert[d1.from].insert(nc2);
                    to_insert[d1.to].insert(nc1);
                    to_insert[d1.to].insert(nc2);
                    to_insert[d2.to].insert(nc1);
                    to_insert[d2.to].insert(nc2);


                  }

              }
              else if (!c1.direct_connection_active && !c2.direct_connection_active){

                //checking if we can bridge the new point
                const struct between_connection_t& b1 = c1.between_connection;
                const struct between_connection_t& b2 = c2.between_connection;

                if (b1.right == b2.left){
                  //bridge connection found

                  struct connection_t nc1, nc2;
                  nc1.direct_connection_active = false;
                  nc2.direct_connection_active = false;

                  struct between_connection_t nb;
                  struct between_connection_t bn;

                  nb.left = b1.left;
                  nb.middle = b1.right;
                  nb.right = b2.right;

                  bn.left = b2.right;
                  bn.middle = b1.right;
                  bn.right = b1.left;

                  nc1.between_connection = nb;
                  nc2.between_connection = bn;

                  if (!to_insert.contains(b1.left)){
                    std::set<struct connection_t> s;
                    to_insert[b1.left] = s;
                  }
                  if (!to_insert.contains(b1.right)){
                    std::set<struct connection_t> s;
                    to_insert[b1.right] = s;
                  }
                  if (!to_insert.contains(b2.right)){
                    std::set<struct connection_t> s;
                    to_insert[b2.right] = s;
                  }

                  to_insert[b1.left].insert(nc1);
                  to_insert[b1.left].insert(nc2);
                  to_insert[b1.right].insert(nc1);
                  to_insert[b1.right].insert(nc2);
                  to_insert[b2.right].insert(nc1);
                  to_insert[b2.right].insert(nc2);

                }

              }


              }


          }
        }


      }

      for (const auto& I : to_insert){
        if (!knowledge.contains(I.first)){
          std::set<struct connection_t> s;
          knowledge[I.first] = s;
        }

        for (const struct connection_t& conn : I.second){
          std::pair<std::set<struct connection_t>::iterator, bool> success = knowledge[I.first].insert(conn);
          if (success.second) change_ocurred = true;
        }
      }

    }
}


void add_direct_coordinate(const std::string& name, std::map<std::string, struct pos_t>& positions, std::map<std::string, std::set<struct connection_t>>& knowledge){

  const struct pos_t& pos = positions[name];

  for (auto name_to_pos : positions){

    const std::string& other_name = name_to_pos.first;
    const struct pos_t& other_pos = name_to_pos.second;

    if (other_name == name) continue;

    //adding the knowledge
    if (!knowledge.contains(name)){
      std::set<struct connection_t> v;
      knowledge[name] = v;
    }
    if (!knowledge.contains(other_name)){
      std::set<struct connection_t> v;
      knowledge[other_name] = v;
    }

    struct direct_connection_t name_to_other_name;
    struct direct_connection_t other_name_to_name;

    name_to_other_name.from = name;
    name_to_other_name.to = other_name;
    name_to_other_name.x_off = other_pos.x - pos.x;
    name_to_other_name.y_off = other_pos.y - pos.y;

    other_name_to_name.from = other_name;
    other_name_to_name.to = name;
    other_name_to_name.x_off = pos.x - other_pos.x;
    other_name_to_name.y_off = pos.y - other_pos.y;


    struct connection_t c1;
    struct connection_t c2;

    c1.direct_connection_active = true;
    c2.direct_connection_active = true;

    c1.direct_connection = name_to_other_name;
    c2.direct_connection = other_name_to_name;

    knowledge[name].insert(c1);
    knowledge[other_name].insert(c2);

  }

  generate_new_between_connections(positions, knowledge);

}

void get_knowledge(shovel_map_t& smap, std::map<std::string, struct pos_t>& positions, std::map<std::string, std::set<struct connection_t>>& knowledge){

  for (auto p : smap){

    const std::string& name = p.first;
    const struct location_t& loc = p.second;

    if (loc.location_type == location_t::location_type_t::DIRECT_COORDINATES){

      struct pos_t pos;
      pos.x = loc.x;
      pos.y = loc.y;

      positions[name] = pos;

      add_direct_coordinate(name, positions, knowledge);

    }
    else if (loc.location_type == location_t::location_type_t::OFFSET){

      struct connection_t c1, c2;
      struct direct_connection_t d1, d2;

      d1.from = name;
      d1.to = loc.location_ref_1;
      d1.x_off = loc.x;
      d1.y_off = loc.y;

      d2.from = loc.location_ref_1;
      d2.to = name;
      d2.x_off = -loc.x;
      d2.y_off = -loc.y;

      c1.direct_connection_active = true;
      c2.direct_connection_active = true;

      c1.direct_connection = d1;
      c2.direct_connection = d2;

      if (!knowledge.contains(name)){
        std::set<struct connection_t> s;
        knowledge[name] = s;
      }
      if (!knowledge.contains(loc.location_ref_1)){
        std::set<struct connection_t> s;
        knowledge[loc.location_ref_1] = s;
      }

      knowledge[name].insert(c1);
      knowledge[name].insert(c2);
      knowledge[loc.location_ref_1].insert(c1);
      knowledge[loc.location_ref_1].insert(c2);

    }
    else if (loc.location_type == location_t::location_type_t::BETWEEN){

      struct connection_t c1, c2;
      struct between_connection_t b1, b2;

      b1.left = loc.location_ref_1;
      b1.middle = name;
      b1.right = loc.location_ref_2;

      b2.left = loc.location_ref_2;
      b2.middle = name;
      b2.right = loc.location_ref_1;

      c1.direct_connection_active = false;
      c2.direct_connection_active = false;

      c1.between_connection = b1;
      c2.between_connection = b2;

      if (!knowledge.contains(name)){
        std::set<struct connection_t> s;
        knowledge[name] = s;
      }
      if (!knowledge.contains(loc.location_ref_1)){
        std::set<struct connection_t> s;
        knowledge[loc.location_ref_1] = s;
      }
      if (!knowledge.contains(loc.location_ref_2)){
        std::set<struct connection_t> s;
        knowledge[loc.location_ref_2] = s;
      }

      knowledge[name].insert(c1);
      knowledge[name].insert(c2);
      knowledge[loc.location_ref_1].insert(c1);
      knowledge[loc.location_ref_1].insert(c2);
      knowledge[loc.location_ref_2].insert(c1);
      knowledge[loc.location_ref_2].insert(c2);

    }

  }

  generate_new_between_connections(positions, knowledge);

}

bool try_to_resolve(const std::string& name,
                    std::stack<std::string>& resolve_stack,
                    std::map<std::string, struct pos_t>& positions,
                    std::map<std::string, std::set<struct connection_t>>& knowledge,
                    std::set<std::string>& being_resolved
                  ){


    if (positions.contains(name)){
      return true;
    }

    bool was_resolved = false;

    const std::set<struct connection_t>& cknow = knowledge[name];

    for (const struct connection_t& conn : cknow){

      if (conn.direct_connection_active){

        const struct direct_connection_t& dc = conn.direct_connection;

        if (dc.to == name && positions.contains(dc.from)){

          const struct pos_t& fpos = positions[dc.from];
          struct pos_t pos;
          pos.x = fpos.x + dc.x_off;
          pos.y = fpos.y + dc.y_off;

          positions[name] = pos;
          was_resolved = true;
          break;
        }
        else if (dc.from == name && positions.contains(dc.to)){

          const struct pos_t& tpos = positions[dc.to];
          struct pos_t pos;
          pos.x = tpos.x - dc.x_off;
          pos.y = tpos.y - dc.y_off;

          positions[name] = pos;
          was_resolved = true;
          break;
        }
        else {

          std::string next = (dc.from == name ? dc.to : dc.from);
          if (!being_resolved.contains(next)){
              resolve_stack.push(next);
              being_resolved.insert(next);
          }

        }

      }
      else{
        //between connections
        const struct between_connection_t& bc = conn.between_connection;

        if (bc.left == name && positions.contains(bc.middle) && positions.contains(bc.right)){

          const struct pos_t& mpos = positions[bc.middle];
          const struct pos_t& rpos = positions[bc.right];

          struct pos_t lpos;

          ll  xdiff, ydiff;

          xdiff = rpos.x - mpos.x;
          ydiff = rpos.y - mpos.y;

          lpos.x = mpos.x - xdiff;
          lpos.y = mpos.y - ydiff;

          positions[name] = lpos;
          was_resolved = true;
          break;

        }
        else if (bc.middle == name && positions.contains(bc.left) && positions.contains(bc.right)){

          const struct pos_t& lpos = positions[bc.left];
          const struct pos_t& rpos = positions[bc.right];

          struct pos_t mpos;

          mpos.x = (lpos.x + rpos.x) >> 1;
          mpos.y = (lpos.y + rpos.y) >> 1;

          positions[name] = mpos;
          was_resolved = true;
          break;

        }
        else if (bc.right == name && positions.contains(bc.middle) && positions.contains(bc.left)){

          const struct pos_t& lpos = positions[bc.left];
          const struct pos_t& mpos = positions[bc.middle];

          struct pos_t rpos;

          ll xdiff, ydiff;

          xdiff = (mpos.x - lpos.x);
          ydiff = (mpos.y - lpos.y);

          rpos.x = mpos.x + xdiff;
          rpos.y = mpos.y + ydiff;

          positions[name] = rpos;
          was_resolved = true;
          break;

        }
        else{

          if (bc.left != name && !being_resolved.contains(bc.left)){
            resolve_stack.push(bc.left);
            being_resolved.insert(bc.left);
          }
          if (bc.middle != name && !being_resolved.contains(bc.middle)){
            resolve_stack.push(bc.middle);
            being_resolved.insert(bc.middle);
          }
          if (bc.right != name && !being_resolved.contains(bc.right)){
            resolve_stack.push(bc.right);
            being_resolved.insert(bc.right);
          }

        }

      }

    }


    return was_resolved;
}

std::string solve2(){

  shovel_map_t smap;
  get_shovel_map(smap);

  std::map<std::string, struct pos_t> positions;
  std::map<std::string, std::set<struct connection_t>> knowledge;

  get_knowledge(smap, positions, knowledge);

  std::stack<std::string> locations_to_resolve;
  std::set<std::string> being_resolved;

  locations_to_resolve.push(X);
  being_resolved.insert(X);

  while (locations_to_resolve.size() > 0){

    const std::string& name = locations_to_resolve.top();

    std::cout << locations_to_resolve.size() << ": " << name << "\n";

    bool resolved = try_to_resolve(name, locations_to_resolve, positions, knowledge, being_resolved);
    if (resolved){
      add_direct_coordinate(name, positions, knowledge);
      locations_to_resolve.pop();
    }

  }


  std::cout << positions.contains(X) << "\n";


  return "";
}
