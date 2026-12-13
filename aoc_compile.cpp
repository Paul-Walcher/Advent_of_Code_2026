#include <iostream>
#include <cstdlib>
#include <string>
#include <filesystem>


std::string get_compile_string(const std::string& fname){

  std::string compile_string;
  compile_string += "g++ -o ";
  compile_string += fname + ".exe ";
  compile_string += fname + ".cpp ";
  compile_string += "-I . ";
  compile_string += "-L . ";
  compile_string += "-laoc_std";

  return compile_string;
}

int main(int argc, char** argv){

  if (argc < 2){
    std::cout << "ERROR: Enter day number.\n";
    return 1;
  }


  for(int i = 1; i < argc; i++){

    std::string compstring = get_compile_string(argv[i]);
    std::system(compstring.c_str());
  }

  return 0;
}
