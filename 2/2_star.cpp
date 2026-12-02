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

  std::map<char, ull> occurrences;

  char marker;
  while (std::cin >> marker){

    if (!occurrences.contains(marker)){
        occurrences[marker] = 0ULL;
    }

    occurrences[marker] += 1ULL;
  }

  char last_c = 'r';

  std::vector<char> rev = {'r', 'v', 'b', 'g', 'y', 'o'};

  for (char x : rev){
      if (occurrences.contains(x)){

          int fdist = static_cast<int>(std::distance(std::find(rev.begin(), rev.end(), last_c), std::find(rev.begin(), rev.end(), x)));

          if (fdist > 0){

              full_distance_travelled += static_cast<ull>(n_markers - fdist);
              occurrences[x] -= 1ULL;
          }

          full_distance_travelled += static_cast<ull>(occurrences[x]) * static_cast<ull>(n_markers);
          last_c = x;
      }

  }


  return full_distance_travelled;
}
