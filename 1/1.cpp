#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <tuple>
#include <algorithm>

typedef std::map<long, unsigned long> lulmap;

const std::string filename = "input.txt";

long long solve();

int main(int argc, char** argv){

  long long ret = solve();

  std::cout << ret << "\n";

  return 0;
}

long long solve(){

  std::ifstream file(filename);

  lulmap occurrences;

  std::string line;

  while (std::getline(file, line)){

    long key = std::stol(line);

    if (!occurrences.contains(key)){
        occurrences[key] = 0LU;
    }

    occurrences[key] += 1LU;

  }

  std::vector<lulmap::iterator> svec;
  for (lulmap::iterator it = occurrences.begin(); it != occurrences.end(); it++){
    svec.push_back(it);
  }

  std::sort(svec.begin(), svec.end(), [](lulmap::iterator& it1, lulmap::iterator& it2){return it1->second > it2->second;});

  long long id1 = static_cast<long long>(svec[0]->first);
  long long id2 = static_cast<long long>(svec[1]->first);
  long long id3 = static_cast<long long>(svec[2]->first);

  return (id1 * id2 * id3);

}
