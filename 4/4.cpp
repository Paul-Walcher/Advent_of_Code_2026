#include <iostream>
#include <string>
#include <map>
#include <vector>

const char QUESTION_MARK = '?';

typedef unsigned long long ull;
typedef std::map<char, std::vector<int>> posmap;

int get_min_repeat(const std::string& line);
bool check_min_repeat(const std::string& line, int repeating_length);
ull solve();
ull solve2();

int main(int argc, char** argv){

  ull res = solve2();

  std::cout << res << "\n";

  return 0;
}

bool check_min_repeat(const std::string& line, int repeating_length){

  std::map<int, char> posmap;

  for(int i = 0; i < repeating_length; i++){
        posmap[i] = line[i];
  }

  for(int i = repeating_length; i < line.size(); i++){

      if (posmap[i % repeating_length] == QUESTION_MARK){
          posmap[i % repeating_length] = line[i];
      }
      else if (line[i] == QUESTION_MARK){
          continue;
      }
      else{
        if (line[i] != posmap[i % repeating_length]) return false;
      }
  }
  return true;
}

int get_min_repeat(const std::string& line){


  if (line.size() == 1) return 1;

  int lsize = line.size();
  lsize <<= 1;

  for(int i = 1; i < line.size(); i++){
    if (check_min_repeat(line, i)) return i;
  }

  return line.size();

}

ull solve(){

  ull total_sum = 0ULL;

  for (std::string line; std::getline(std::cin, line);){

    int minlen = get_min_repeat(line);
    total_sum += static_cast<ull>(minlen);

  }

  return total_sum;
}

ull solve2(){

  ull total_sum = 0ULL;
  std::string full_line;

  for (std::string line; std::getline(std::cin, line);){
      full_line += line;
  }

  std::cout << full_line << "\n";

  int minlen = get_min_repeat(full_line);
  total_sum += static_cast<ull>(minlen);

  return total_sum;

}
