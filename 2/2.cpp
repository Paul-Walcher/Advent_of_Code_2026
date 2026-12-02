#include <iostream>
#include <vector>
#include <map>

#include <algorithm>

typedef unsigned long long ull;

const std::vector<char> positions = {'r', 'o', 'y', 'g', 'b', 'v'};
std::map<char, int> c_to_pos;
int n_markers;


ull solve();

int main(int argc, char** argv){

  //creating the map
  for (std::vector<char>::const_iterator it = positions.cbegin(); it != positions.cend(); it++){
      c_to_pos[*it] = static_cast<int>(std::distance(positions.cbegin(), it));
  }
  n_markers = static_cast<int>(positions.size());

  ull distance = solve();

  std::cout << distance << "\n";

  return 0;
}

ull solve(){

  ull full_distance_travelled = 0ULL;

  int cpos = c_to_pos['r'];

  char marker;
  while (std::cin >> marker){

    int mpos = c_to_pos[marker];

    if (mpos > cpos){
        //subtracting works
        full_distance_travelled += static_cast<ull>(mpos - cpos);
    }
    else{
        full_distance_travelled += static_cast<ull>(n_markers - (cpos - mpos));
    }

    cpos = mpos;

  }

  return full_distance_travelled;
}
