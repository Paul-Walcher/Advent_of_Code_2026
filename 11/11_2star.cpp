#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <regex>
#include <format>
#include <queue>
#include <memory>

#include "../aoc_std.h"

struct condition_t;
struct instruction_t;

class ReverseCalculator;

using instruction_list_t = std::vector<instruction_t>;

const std::string LT_STRING = "<";
const std::string GT_STRING = ">";
const std::string PLUS_STRING = "+";
const std::string MINUS_STRING = "-";
const std::string ACCUMULATOR = "acc";
const __int128 VALUE = 2026;

struct condition_t{

  enum type_t{
    LESS_THAN,
    GREATER_THAN,
    EMPTY //empty condition returns always true
  };

  enum type_t type;
  __int128 condition_arg;

  bool apply(const __int128&) const;

};

struct instruction_t{

  enum type_t{
    PLUS,
    MINUS
  };

  struct condition_t condition;
  __int128 summation_arg;
  bool accumulator_is_left_arg = false;
  enum type_t type;

  __int128 apply(const __int128&) const;
  std::unordered_set<__int128> inverse(const __int128&) const;

};

class ReverseCalculator{

  protected:

    struct calculation_t;
    struct pending_calculation_t;

    using result_map_t = std::vector<std::unordered_map<__int128, __int128>>;
    using pending_calculation_map_t = std::unordered_map<int, std::unordered_map<__int128, std::vector<std::shared_ptr<struct pending_calculation_t>>>>;

  protected:

    struct calculation_t{

      int previous_instructions;
      __int128 result_value;

      bool operator<(const struct calculation_t& other) const {

        if (previous_instructions != other.previous_instructions) return (previous_instructions < other.previous_instructions);
        return (result_value < other.result_value);

      }

      bool operator==(const struct calculation_t& other) const {
        return ((previous_instructions == other.previous_instructions) && (result_value == other.result_value));
      }

    };

    struct calculation_hash_t{

      size_t operator()(const calculation_t& calc) const{
        size_t a = std::hash<__int128>()(calc.previous_instructions);
        size_t b = std::hash<__int128>()(calc.result_value);

        return aoc::combine_hash(a, b);
      }

    };

    struct pending_calculation_t{

      struct calculation_t calculation_ref;

      int n_pending_calculations;
      __int128 n_possible_inputs;

    };

    instruction_list_t* instruction_list = nullptr;

    void resolve_dependency_chain(result_map_t&, pending_calculation_map_t&, const struct calculation_t&) const;

  public:

    ReverseCalculator(instruction_list_t&);

    __int128 operator()(const __int128&);
};

void get_instructions(instruction_list_t&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
}

__int128 solve() {

  instruction_list_t instruction_list;
  get_instructions(instruction_list);

  ReverseCalculator calc(instruction_list);

  return (calc(VALUE));
}

void get_instructions(instruction_list_t& instruction_list){

  instruction_list.clear();

  std::string plus_or_minus = R"((\+|-))";
  std::string gt_or_lt = R"(([<>]))";
  std::string acc_or_num_group = std::vformat(R"(({0}|[+-]?\d+))", std::make_format_args(ACCUMULATOR));
  std::string no_condition_regex_string = std::vformat(
                                                R"({0}\s+=\s+{1}\s+{2}\s+{1})",
                                                std::make_format_args(
                                                                        ACCUMULATOR,
                                                                        acc_or_num_group,
                                                                        plus_or_minus
                                                                      )
                                              );

  std::string condition_regex_string = std::vformat(
                                                      R"({0}\s+if\s+{1}\s+{2}\s+{3})",
                                                      std::make_format_args(
                                                                              no_condition_regex_string,
                                                                              ACCUMULATOR,
                                                                              gt_or_lt,
                                                                              acc_or_num_group
                                                                            )
                                                    );

  std::regex no_condition_regex(no_condition_regex_string + "(.*)");
  std::regex condition_regex(condition_regex_string + "(.*)");

  std::string line;

  while (std::getline(std::cin, line)){

    std::smatch cmatch, no_cmatch;

    bool no_condition_matched = std::regex_match(line, no_cmatch, no_condition_regex);
    bool condition_matched = std::regex_match(line, cmatch, condition_regex);

    if (condition_matched){

      std::string arg1, pm, arg2, gt_lt, num;

      arg1 = cmatch[1];
      pm = cmatch[2];
      arg2 = cmatch[3];
      gt_lt = cmatch[4];
      num = cmatch[5];

      struct instruction_t instruction;

      if (gt_lt == LT_STRING){
        instruction.condition.type = condition_t::type_t::LESS_THAN;
      }
      else if (gt_lt == GT_STRING){
        instruction.condition.type = condition_t::type_t::GREATER_THAN;
      }
      else {
        throw std::runtime_error("Condition needs to be < or >");
      }

      instruction.condition.condition_arg = std::stoll(num);

      if (pm == PLUS_STRING){

        instruction.type = instruction_t::type_t::PLUS;
        if (arg1 == ACCUMULATOR) instruction.summation_arg = std::stoll(arg2);
        else if (arg2 == ACCUMULATOR) instruction.summation_arg = std::stoll(arg1);
        else throw std::runtime_error("The accumulator needs to be present in the instruction");
      }
      else if (pm == MINUS_STRING){

        instruction.type = instruction_t::type_t::MINUS;
        if (arg1 == ACCUMULATOR) {
          instruction.summation_arg = std::stoll(arg2);
          instruction.accumulator_is_left_arg = true;
        }
        else if (arg2 == ACCUMULATOR) {
          instruction.summation_arg = std::stoll(arg1);
          instruction.accumulator_is_left_arg = false;
        }
        else throw std::runtime_error("The accumulator needs to be present in the instruction");

      }
      else {
        throw std::runtime_error("Instruction has to be either + or -");
      }

      instruction_list.push_back(instruction);


    }
    else if (no_condition_matched){

      std::string arg1, pm, arg2;

      arg1 = no_cmatch[1];
      pm = no_cmatch[2];
      arg2 = no_cmatch[3];

      struct instruction_t instruction;

      instruction.condition.type = condition_t::type_t::EMPTY;

      if (pm == PLUS_STRING){

        instruction.type = instruction_t::type_t::PLUS;
        if (arg1 == ACCUMULATOR) instruction.summation_arg = std::stoll(arg2);
        else if (arg2 == ACCUMULATOR) instruction.summation_arg = std::stoll(arg1);
        else throw std::runtime_error("The accumulator needs to be present in the instruction");
      }
      else if (pm == MINUS_STRING){

        instruction.type = instruction_t::type_t::MINUS;
        if (arg1 == ACCUMULATOR) {
          instruction.summation_arg = std::stoll(arg2);
          instruction.accumulator_is_left_arg = true;
        }
        else if (arg2 == ACCUMULATOR) {
          instruction.summation_arg = std::stoll(arg1);
          instruction.accumulator_is_left_arg = false;
        }
        else throw std::runtime_error("The accumulator needs to be present in the instruction");

    }
    else throw std::runtime_error("FAULTY INSTRUCTION GIVEN");

    instruction_list.push_back(instruction);

  }

  }
}



bool condition_t::apply(const __int128& arg) const {

  if (this->type == type_t::EMPTY) return true;
  else if (this->type == type_t::LESS_THAN) return (arg < this->condition_arg);
  else if (this->type == type_t::GREATER_THAN) return (arg > this->condition_arg);
  else return false;
}

__int128 instruction_t::apply(const __int128& arg) const {

  if (this->condition.apply(arg)) {
    if (this->type == instruction_t::type_t::PLUS){
      return (arg + this->summation_arg);
    }
    else if (this->type == instruction_t::type_t::MINUS){
      if (accumulator_is_left_arg){
        return (arg - this->summation_arg);
      }
      else{
        return (this->summation_arg - arg);
      }
    }
    else {
      throw std::runtime_error("Invalid type");
    }
  }
  else return arg;
}

std::unordered_set<__int128> instruction_t::inverse(const __int128& arg) const {

  std::unordered_set<__int128> inverse_args;

  __int128 inverse_res = 0;

  if (this->type == instruction_t::type_t::PLUS){
    inverse_res = (arg - this->summation_arg);
  }
  else if (this->type == instruction_t::type_t::MINUS){

    if (accumulator_is_left_arg){
      inverse_res = (arg + this->summation_arg);
    }
    else {
      inverse_res = (this->summation_arg - arg);

    }

  }

  if (this->condition.apply(inverse_res)) inverse_args.insert(inverse_res);

  if (!this->condition.apply(arg)) inverse_args.insert(arg);

  return inverse_args;
}

ReverseCalculator::ReverseCalculator(instruction_list_t& instruction_list){
  this->instruction_list = &instruction_list;
}

void ReverseCalculator::resolve_dependency_chain(
                                                  typename ReverseCalculator::result_map_t& known_results,
                                                  typename ReverseCalculator::pending_calculation_map_t& dependency_map,
                                                  const struct calculation_t& resolved_calculation
                                                )
                                                const{

    std::queue<struct calculation_t> resolved_calculations;
    resolved_calculations.push(resolved_calculation);

    while(resolved_calculations.size() > 0){

      struct calculation_t calc = std::move(resolved_calculations.front());
      resolved_calculations.pop();

      if (!dependency_map.contains(calc.previous_instructions)
            ||
          !dependency_map[calc.previous_instructions].contains(calc.result_value)
        ){
          //no pending calculations for this result, continue
          continue;
        }

      else{
        //pending calculations are waiting for this calculation

        //getting the value that was calculated
        __int128 prev_results = known_results[calc.previous_instructions][calc.result_value];

        for (const std::shared_ptr<struct pending_calculation_t>& pending_ref : dependency_map[calc.previous_instructions][calc.result_value]){

          pending_ref->n_possible_inputs += prev_results;
          pending_ref->n_pending_calculations -= 1;

          if (pending_ref->n_pending_calculations == 0){

            //we have fully resolved a pending calculation
            //we can enter the value, then add it to the resolved chain
            known_results [pending_ref->calculation_ref.previous_instructions]
                          [pending_ref->calculation_ref.result_value] = pending_ref->n_possible_inputs;

            //add it to the resolve chain
            resolved_calculations.push(pending_ref->calculation_ref);

          }

        }

        //removing the values from the dependency map
        dependency_map[calc.previous_instructions].erase(dependency_map[calc.previous_instructions].find(calc.result_value));

      }

    }

}

__int128 ReverseCalculator::operator()(const __int128& result_value){

  int n_instructions = this->instruction_list->size();

  //this maps like this: known_results[n_previous_instructions][number] = n_possible_inputs
  result_map_t known_results(n_instructions+1);
  pending_calculation_map_t dependency_map;
  std::unordered_set<struct calculation_t, struct calculation_hash_t> queued_calculations;

  //this is the list of calculations needed to be finished
  std::queue<struct calculation_t> calculations;

  struct calculation_t start {n_instructions, VALUE};
  calculations.push(start);
  queued_calculations.insert(start);

  while(calculations.size() > 0){

    std::cout << calculations.size() << "\n";

    struct calculation_t calc = std::move(calculations.front());
    calculations.pop();

    queued_calculations.erase(queued_calculations.find(calc));

    //checking if the calculation can be finished
    if (calc.previous_instructions == 0){
      //finished, only one possible
      known_results[0][calc.result_value] = 1;
      resolve_dependency_chain(known_results, dependency_map, calc);
      continue;
    }
    else{

      instruction_t* inst = &((*instruction_list)[calc.previous_instructions-1]);
      //getting the values we need to explore
      std::unordered_set<__int128> prev_results = inst->inverse(calc.result_value);

      //checking if all values to be known are available
      bool all_available = true;

      for(const __int128& input : prev_results){

        if (!known_results[calc.previous_instructions - 1].contains(input)){
          all_available = false;
          break;
        }
      }

      if (all_available){

        //all needed parts are known, insert and resolve
        __int128 n_prev_inputs = 0;

        for(const __int128& input : prev_results){
          n_prev_inputs += known_results[calc.previous_instructions-1][input];
        }

        //inserting
        known_results[calc.previous_instructions][calc.result_value] = n_prev_inputs;

        resolve_dependency_chain(known_results, dependency_map, calc);
        continue;
      }
      else{

        //needs to be calculated
        std::shared_ptr<struct pending_calculation_t> pending = std::make_shared<struct pending_calculation_t>();

        pending->calculation_ref = calc;
        pending->n_pending_calculations = 0;
        pending->n_possible_inputs = 0;

        for (const __int128& input : prev_results){

          //check if we know the input
          if (known_results[calc.previous_instructions - 1].contains(input)){
            pending->n_possible_inputs += known_results[calc.previous_instructions - 1][input];
          }
          else{

            //not known
            pending->n_pending_calculations += 1;

            if (!dependency_map.contains(calc.previous_instructions - 1)){
              std::unordered_map<__int128, std::vector<std::shared_ptr<struct pending_calculation_t>>> mp;
              dependency_map[calc.previous_instructions - 1] = mp;
            }
            if (!dependency_map[calc.previous_instructions - 1].contains(input)){
              std::vector<std::shared_ptr<struct pending_calculation_t>> vec;
              dependency_map[calc.previous_instructions - 1][input] = vec;
            }

            dependency_map[calc.previous_instructions - 1][input].push_back(pending);
            //pushing the new task
            struct calculation_t new_calc {calc.previous_instructions - 1, input};
            if (!queued_calculations.contains(new_calc)){
                calculations.push(new_calc);
                queued_calculations.insert(new_calc);
            }

          }

        }

      }

    }

  }

  return known_results[n_instructions][VALUE];
}
