#include <iostream>
#include <memory>
#include <string>
#include <format>
#include <vector>
#include <regex>

#include "../aoc_std.h"

//class definitions
template<class... Args>
class Condition;

template<class A1>
class UnaryCondition;

template<class A1, class A2>
class BinaryCondition;

template<class T>
class LessThanCondition;

template<class T>
class GreaterThanCondition;

template<class T>
class AccumulatorCondition;

template<class R, class... Args>
class Instruction;

template<class R, class A1>
class UnaryInstruction;

template<class R, class A1, class A2>
class BinaryInstruction;

template<class T>
class AddInstruction;

template<class T>
class SubtractInstruction;

template<class T>
class AccumulatorInstruction;

//CONSTANTS
const std::string ACCUMULATOR = "acc";
const std::string LT = "<";
const std::string GT = ">";
const std::string PLUS = "+";
const std::string MINUS = "-";

const __int128 ACC_START_VALUE = 6106578;

enum side_t {LEFT, RIGHT};

template<class... Args>
class Condition {
public:
    virtual ~Condition() = default;

    virtual bool operator()(const Args&... args) const = 0;
};


template<class A1>
class UnaryCondition : public Condition<A1> {

  public:

    virtual bool operator()(const A1&) const = 0;

};

template<class A1, class A2>
class BinaryCondition : public Condition<A1, A2> {

  public:

    virtual bool operator()(const A1&, const A2&) const = 0;

};

template<class T>
class LessThanCondition : public BinaryCondition<T, T> {

  public:

    bool operator()(const T&, const T&) const;
};

template<class T>
class GreaterThanCondition : public BinaryCondition<T, T> {

  public:

    bool operator()(const T&, const T&) const;
};

template<class R, class... Args>
class Instruction{

  protected:

    std::shared_ptr<Condition<const Args&...>> condition = nullptr;

  public:

    Instruction();
    Instruction(const std::shared_ptr<Condition<const Args&...>>&);

    virtual R operator()(const Args&... args) const = 0;

};

template<class R, class A1>
class UnaryInstruction : public Instruction<R, A1> {

  public:

    UnaryInstruction();
    UnaryInstruction(const std::shared_ptr<UnaryCondition<A1>>&);

    virtual R operator()(const A1&) const = 0;
};

template<class R, class A1, class A2>
class BinaryInstruction : public Instruction<R, A1, A2> {

  public:

    BinaryInstruction();
    BinaryInstruction(const std::shared_ptr<BinaryCondition<A1, A2>>&);

    virtual R operator()(const A1&, const A2&) const = 0;

};

template<class T>
class AddInstruction : public BinaryInstruction<T, T, T> {

  public:


    AddInstruction();
    AddInstruction(const std::shared_ptr<BinaryCondition<T, T>>&);

    T operator()(const T&, const T&) const;
};

template<class T>
class SubtractInstruction : public BinaryInstruction<T, T, T> {

  public:


    SubtractInstruction();
    SubtractInstruction(const std::shared_ptr<BinaryCondition<T, T>>&);

    T operator()(const T&, const T&) const;
};

template<class T>
class AccumulatorCondition : BinaryCondition<T, T>{

  protected:

    enum side_t acc_pos;
    std::shared_ptr<BinaryCondition<T, T>> condition = nullptr;

  public:

    AccumulatorCondition(const enum side_t&, const std::shared_ptr<BinaryCondition<T, T>>&);

    bool operator()(const T&, const T&) const;
};

template<class T>
class AccumulatorInstruction : UnaryInstruction<T, T>{

  protected:

    std::shared_ptr<AccumulatorCondition<T>> condition = nullptr;
    std::shared_ptr<BinaryInstruction<T, T, T>> instruction = nullptr;

    enum side_t acc_pos;
    T second_arg;
    T condition_arg;

  public:

    AccumulatorInstruction(const enum side_t&, const T&, const T&, const std::shared_ptr<BinaryInstruction<T, T, T>>&, const std::shared_ptr<AccumulatorCondition<T>>&);

    T operator()(const T&) const;
};

void get_instructions(std::vector<std::shared_ptr<AccumulatorInstruction<__int128>>>&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
}

void get_instructions(std::vector<std::shared_ptr<AccumulatorInstruction<__int128>>>& instruction_list){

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

  std::cout << no_condition_regex_string << "\n";
  std::cout << condition_regex_string << "\n";

  std::regex no_condition_regex(no_condition_regex_string + "(.*)");
  std::regex condition_regex(condition_regex_string + "(.*)");

  std::string line;

  while (std::getline(std::cin, line)){

    std::smatch cmatch, no_cmatch;

    bool no_condition_matched = std::regex_match(line, no_cmatch, no_condition_regex);
    bool condition_matched = std::regex_match(line, cmatch, condition_regex);

    if (condition_matched){
      //string with condition

      std::string arg1, pm, arg2, gt_lt, num;

      arg1 = cmatch[1];
      pm = cmatch[2];
      arg2 = cmatch[3];
      gt_lt = cmatch[4];
      num = cmatch[5];

      std::shared_ptr<BinaryCondition<__int128, __int128>> sub_condition = nullptr;

      if (gt_lt == LT){
        sub_condition = std::make_shared<LessThanCondition<__int128>>();
      }
      else if (gt_lt == GT){
        sub_condition = std::make_shared<GreaterThanCondition<__int128>>();
      }

      enum side_t left = side_t::LEFT;
      std::shared_ptr<AccumulatorCondition<__int128>> acc_cond
                                                      =
                                                      std::make_shared<AccumulatorCondition<__int128>>(
                                                          left,
                                                          sub_condition
                                                      );

      std::shared_ptr<BinaryInstruction<__int128, __int128, __int128>> sub_instruction = nullptr;

      if (pm == PLUS){
        sub_instruction = std::make_shared<AddInstruction<__int128>>();
      }
      else if (pm == MINUS){
        sub_instruction = std::make_shared<SubtractInstruction<__int128>>();
      }

      std::shared_ptr<AccumulatorInstruction<__int128>> acc_instruction = nullptr;

      enum side_t acc_side = (arg1 == ACCUMULATOR ? side_t::LEFT : side_t::RIGHT);
      __int128 second_arg = (arg1 == ACCUMULATOR ? std::stoll(arg2) : std::stoll(arg1));
      __int128 condition_arg = std::stoll(num);

      acc_instruction = std::make_shared<AccumulatorInstruction<__int128>>(
                                                                            acc_side,
                                                                            second_arg,
                                                                            condition_arg,
                                                                            sub_instruction,
                                                                            acc_cond
                                                                            );
      instruction_list.push_back(acc_instruction);

    }//condition matched
    else{
      std::string arg1, pm, arg2;

      arg1 = no_cmatch[1];
      pm = no_cmatch[2];
      arg2 = no_cmatch[3];

      std::shared_ptr<BinaryInstruction<__int128, __int128, __int128>> sub_instruction = nullptr;

      if (pm == PLUS){
        sub_instruction = std::make_shared<AddInstruction<__int128>>();
      }
      else if (pm == MINUS){
        sub_instruction = std::make_shared<SubtractInstruction<__int128>>();
      }

      enum side_t acc_side = (arg1 == ACCUMULATOR ? side_t::LEFT : side_t::RIGHT);
      __int128 second_arg = (arg1 == ACCUMULATOR ? std::stoll(arg2) : std::stoll(arg1));
      __int128 condition_arg = 0;
      std::shared_ptr<AccumulatorCondition<__int128>> acc_cond = nullptr;

      std::shared_ptr<AccumulatorInstruction<__int128>> acc_instruction = nullptr;

      acc_instruction = std::make_shared<AccumulatorInstruction<__int128>>(
                                                                            acc_side,
                                                                            second_arg,
                                                                            condition_arg,
                                                                            sub_instruction,
                                                                            acc_cond
                                                                            );
      instruction_list.push_back(acc_instruction);

    }

  }

}

__int128 solve(){

  std::vector<std::shared_ptr<AccumulatorInstruction<__int128>>> instruction_list;
  get_instructions(instruction_list);


  __int128 acc = ACC_START_VALUE;

  for (const std::shared_ptr<AccumulatorInstruction<__int128>>& instruction : instruction_list){
    acc = (*instruction)(acc);
    std::cout << aoc::to_string(acc) << "\n";
  }

  return acc;
}

//============
// CONDITIONS
//============

template<class T>
bool LessThanCondition<T>::operator()(const T& arg1, const T& arg2) const {
  return (arg1 < arg2);
}

template<class T>
bool GreaterThanCondition<T>::operator()(const T& arg1, const T& arg2) const {
  return (arg1 > arg2);
}

//==============
// INSTRUCTIONS
//==============

template<class R, class... Args>
Instruction<R, Args...>::Instruction(){}

template<class R, class... Args>
Instruction<R, Args...>::Instruction(const std::shared_ptr<Condition<const Args&...>>& condition){
  this->condition = condition;
}

template<class R, class A1>
UnaryInstruction<R, A1>::UnaryInstruction() : Instruction<R, A1>() {
}

template<class R, class A1>
UnaryInstruction<R, A1>::UnaryInstruction(const std::shared_ptr<UnaryCondition<A1>>& condition) : Instruction<R, A1>(condition) {
  this->condition = condition;
}

template<class R, class A1, class A2>
BinaryInstruction<R, A1, A2>::BinaryInstruction() : Instruction<R, A1, A2>() {
}

template<class R, class A1, class A2>
BinaryInstruction<R, A1, A2>::BinaryInstruction(const std::shared_ptr<BinaryCondition<A1, A2>>& condition): Instruction<R, A1, A2>(condition) {
}

template<class T>
AddInstruction<T>::AddInstruction() : BinaryInstruction<T, T, T>() {}

template<class T>
AddInstruction<T>::AddInstruction(const std::shared_ptr<BinaryCondition<T, T>>& condition) : BinaryInstruction<T, T, T>(condition) {}

template<class T>
T AddInstruction<T>::operator()(const T& arg1, const T& arg2) const {
  return (arg1 + arg2);
}

template<class T>
SubtractInstruction<T>::SubtractInstruction() : BinaryInstruction<T, T, T>() {}

template<class T>
SubtractInstruction<T>::SubtractInstruction(const std::shared_ptr<BinaryCondition<T, T>>& condition) : BinaryInstruction<T, T, T>(condition) {}

template<class T>
T SubtractInstruction<T>::operator()(const T& arg1, const T& arg2) const {
  return (arg1 - arg2);
}

template<class T>
AccumulatorCondition<T>::AccumulatorCondition(const enum side_t& acc_pos, const std::shared_ptr<BinaryCondition<T, T>>& condition) : BinaryCondition<T, T>()
{
  this->acc_pos = acc_pos;
  this->condition = condition;
}

template<class T>
bool AccumulatorCondition<T>::operator()(const T& acc, const T& arg) const {

  T left_val, right_val;

  if (this->acc_pos == side_t::LEFT){
    left_val = acc;
    right_val = arg;
  }
  else{
    left_val = arg;
    right_val = acc;
  }
  return ((*this->condition)(left_val, right_val));
}

template<class T>
AccumulatorInstruction<T>::AccumulatorInstruction(
                                                  const enum side_t& acc_pos,
                                                  const T& second_arg,
                                                  const T& condition_arg,
                                                  const std::shared_ptr<BinaryInstruction<T, T, T>>& instruction,
                                                  const std::shared_ptr<AccumulatorCondition<T>>& condition
                                                ){
    this->acc_pos = acc_pos;
    this->second_arg = second_arg;
    this->condition_arg = condition_arg;
    this->instruction = instruction;
    this->condition = condition;
}

template<class T>
T AccumulatorInstruction<T>::operator()(const T& accumulator_value) const {

  T left_val, right_val;

  if (this->acc_pos == side_t::LEFT){
    left_val = accumulator_value;
    right_val = this->second_arg;
  }
  else{
    left_val = this->second_arg;
    right_val = accumulator_value;
  }

  bool condition_applied = true;

  if (static_cast<bool>(this->condition)){
    condition_applied = ((*this->condition)(accumulator_value, this->condition_arg));
  }

  if (condition_applied){
    return ((*this->instruction)(left_val, right_val));
  }
  else{
    return accumulator_value;
  }
}
