#include <iostream>
#include <cstdlib>
#include <string>
#include <filesystem>

int main(int argc, char** argv){

  if (argc != 2){
    std::cout << "ERROR: Enter day number.\n";
    return 1;
  }

  std::string number_str(argv[1]);

  std::string compile_string;
  compile_string += "g++ -o ";
  compile_string += number_str + ".exe ";
  compile_string += "aoc_std.o ";
  compile_string += number_str + "/" + number_str + ".cpp ";
  compile_string += "-I . ";

  //executing
  std::string move_string;
  move_string += "mv " + number_str + ".exe " + number_str + "/" + number_str + ".exe ";

  std::system(compile_string.c_str());
  std::system(move_string.c_str());

  return 0;
}
