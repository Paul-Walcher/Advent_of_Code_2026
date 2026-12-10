#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>

typedef unsigned long long ull;

const char INSTRUCTION_START_CHAR = '[';
const char INSTRUCTION_END_CHAR = ']';
const char MULT_CHAR = '*';
const char DIV_CHAR = '/';
const std::string REPLACE_STR = "->";
const std::string OCTAL_STR = "oct";
const std::string BACKSPACE_STR = "bksp";

enum instruction_t{
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE_NUMBER,
    OCTAL,
    BACKSPACE
};

struct instruction{

    enum instruction_t instruction_type;
    int n1 = 0;
    int n2 = 0;

};

std::vector<struct instruction> get_instructions();
ull octalize(ull number);

ull solve();
ull solve2();

int main(int argc, char** argv){

  ull solution = solve2();

  std::cout << solution << "\n";

  return 0;
}

std::vector<struct instruction> get_instructions(){

  std::vector<struct instruction> instructions;

  bool inside_bracket = false;
  bool second_number_active = false;
  char c;
  std::string number1 = "";
  std::string number2 = "";

  while (std::cin >> c){

    if (c == INSTRUCTION_START_CHAR){
      inside_bracket = true;
    }
    else if (c == INSTRUCTION_END_CHAR){
      inside_bracket = false;

      struct instruction inst;

      if (number2 != ""){

          inst.instruction_type = instruction_t::REPLACE_NUMBER;
          inst.n1 = std::stoi(number1);
          inst.n2 = std::stoi(number2);
      }
      else if(number1[0] == MULT_CHAR){
          inst.instruction_type = instruction_t::MULTIPLY;
          inst.n1 = std::stoi( number1.substr(1, number1.size()-1) );
      }
      else if(number1[0] == DIV_CHAR){
          inst.instruction_type = instruction_t::DIVIDE;
          inst.n1 = std::stoi( number1.substr(1, number1.size()-1) );
      }
      else if(number1 == OCTAL_STR){
          inst.instruction_type = instruction_t::OCTAL;
      }
      else if(number1 == BACKSPACE_STR){
          inst.instruction_type = instruction_t::BACKSPACE;
      }
      else{
          inst.instruction_type = instruction_t::APPEND;
          inst.n1 = std::stoi(number1);
      }

      number1 = "";
      number2 = "";
      second_number_active = false;

      instructions.push_back(inst);
    }
    else if (inside_bracket){

        if (number1.size() >= 2 && number1.substr(number1.size() - 2, 2) == REPLACE_STR){
            number1 = number1.substr(0, number1.size()-2);
            second_number_active = true;
            number2 += c;
        }
        else if (!second_number_active){
            number1 += c;
        }
        else{
            number2 += c;
        }

    }

  }

  return instructions;

}

ull octalize(ull number){
    //octalizes a number
    std::string number_as_str = "";

    ull largest_exp = 1ULL;

    while (largest_exp <= number) largest_exp *= 8ULL;
    largest_exp /= 8ULL;

    while (largest_exp > 1ULL){

      if (largest_exp <= number){
        ull div = number / largest_exp;
        number_as_str += std::to_string(div);
        number -= (div * largest_exp);
      }
      else{
          number_as_str += "0";
      }
      largest_exp /= 8ULL;
    }

    number_as_str += std::to_string(number);

    return std::stoull(number_as_str);

}

ull solve(){

  ull solution = 0ULL;

  std::vector<struct instruction> instructions = get_instructions();

  std::set<ull> final_numbers;
  std::set<ull> found_numbers = {0ULL};


  const int max_generations = 3;

  std::map<int, std::set<ull>> generation_to_numbers;

  for(int z = 0; z <= max_generations; z++){
      std::set<ull> S;
      generation_to_numbers[z] = S;
  }

  generation_to_numbers[0].insert(0ULL);


  for (int i = 0; i < generation_to_numbers.size()-1; i++){

      std::set<ull> S = generation_to_numbers[i];

      for (ull fn : S){

        for(struct instruction& inst : instructions){

            ull new_number = 0ULL;

            if (inst.instruction_type == instruction_t::APPEND){
                std::string fns = std::to_string(fn);
                std::string app = std::to_string(inst.n1);

                new_number = std::stoull(fns + app);
            }
            else if (inst.instruction_type == instruction_t::MULTIPLY){
                new_number = fn * static_cast<ull>(inst.n1);
            }
            else if (inst.instruction_type == instruction_t::DIVIDE && inst.n1 != 0){
                new_number = fn / static_cast<ull>(inst.n1);
            }
            else if (inst.instruction_type == instruction_t::REPLACE_NUMBER){

                std::string original = std::to_string(fn);
                char rd = std::to_string(inst.n1)[0];
                char nd = std::to_string(inst.n2)[0];

                for (int i = 0; i < original.size(); i++){
                    if (original[i] == rd) original[i] = nd;
                }

                new_number = std::stoull(original);
            }
            else if (inst.instruction_type == instruction_t::OCTAL){
                new_number = octalize(fn);
            }
            else if (inst.instruction_type == instruction_t::BACKSPACE){

                std::string nstring = std::to_string(fn);
                if (nstring.size() == 1) new_number = 0ULL;
                else{
                    nstring = nstring.substr(0, nstring.size()-1);
                    new_number = std::stoull(nstring);
                }
            }

          if (generation_to_numbers[i+1].find(new_number) == generation_to_numbers[i+1].end()){
              generation_to_numbers[i+1].insert(new_number);
          }

      }
    }

  }

  //calculating the result
  for (ull n: generation_to_numbers[max_generations]){
    solution += n;
  }
  return solution;
}

ull solve2(){

  ull solution = 0ULL;

  std::vector<struct instruction> instructions = get_instructions();

  std::set<ull> final_numbers;
  std::set<ull> found_numbers = {0ULL};

  bool new_number_was_found = true;

  while (new_number_was_found){

      new_number_was_found = false;

      std::set<ull> new_numbers;
      std::set<ull> no_change_numbers;

      for (ull fn : found_numbers){

        bool any_new_number_found = false;

        for(struct instruction& inst : instructions){

            ull new_number = 0ULL;

            if (inst.instruction_type == instruction_t::APPEND){
                std::string fns = std::to_string(fn);
                std::string app = std::to_string(inst.n1);

                new_number = std::stoull(fns + app);
            }
            else if (inst.instruction_type == instruction_t::MULTIPLY){
                new_number = fn * static_cast<ull>(inst.n1);
            }
            else if (inst.instruction_type == instruction_t::DIVIDE && inst.n1 != 0){
                new_number = fn / static_cast<ull>(inst.n1);
            }
            else if (inst.instruction_type == instruction_t::REPLACE_NUMBER){

                std::string original = std::to_string(fn);
                char rd = std::to_string(inst.n1)[0];
                char nd = std::to_string(inst.n2)[0];

                for (int i = 0; i < original.size(); i++){
                    if (original[i] == rd) original[i] = nd;
                }

                new_number = std::stoull(original);
            }
            else if (inst.instruction_type == instruction_t::OCTAL){
                new_number = octalize(fn);
            }
            else if (inst.instruction_type == instruction_t::BACKSPACE){

                std::string nstring = std::to_string(fn);
                if (nstring.size() == 1) new_number = 0ULL;
                else{
                    nstring = nstring.substr(0, nstring.size()-1);
                    new_number = std::stoull(nstring);
                }
            }

            std::set<ull>::iterator it1, it2;
            it1 = found_numbers.find(new_number);
            it2 = final_numbers.find(new_number);

            if (it1 == found_numbers.end() && it2 == final_numbers.end() && new_number < 10000){

                new_number_was_found = true;
                any_new_number_found = true;

                new_numbers.insert(new_number);

            }
      }

      if (!any_new_number_found){
          no_change_numbers.insert(fn);
      }

    }

    for (ull n : no_change_numbers){
        found_numbers.erase( found_numbers.find(n) );
        final_numbers.insert(n);
    }
    for (ull n : new_numbers){
        found_numbers.insert(n);
    }

  }

  //calculating the result
  for (ull n: final_numbers){
    solution += n;
  }
  return solution;
}
