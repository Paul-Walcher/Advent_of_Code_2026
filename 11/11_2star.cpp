#include <iostream>
#include <memory>
#include <string>
#include <format>
#include <vector>
#include <regex>
#include <tuple>
#include <unordered_set>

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

const __int128 ACC_START_VALUE = 2026;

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

    virtual ~Instruction() = default;
    Instruction();
    Instruction(const std::shared_ptr<Condition<const Args&...>>&);

    virtual bool has_condition() const;
    virtual bool apply_condition(const Args&...) const;

    virtual R operator()(const Args&... args) const = 0;

};

template<class R, class A1>
class UnaryInstruction : public Instruction<R, A1> {

  public:

    UnaryInstruction();
    UnaryInstruction(const std::shared_ptr<UnaryCondition<A1>>&);

    virtual R operator()(const A1&) const = 0;
    virtual void inverse(const R&, std::unordered_set<A1>&) const = 0;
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
class UnaryAddInstruction : public UnaryInstruction<T, T> {

  protected:

    std::shared_ptr<BinaryCondition<T, T>> binary_condition;
    enum side_t acc_pos;
    T fixed_arg;
    T condition_arg;

  public:


    UnaryAddInstruction();
    UnaryAddInstruction(const std::shared_ptr<BinaryCondition<T, T>>&, const enum side_t&, const T&, const T&);

    bool has_condition() const;
    bool apply_condition(const T&) const;

    T operator()(const T&) const;
    void inverse(const T&, std::unordered_set<T>&) const;
};

template<class T>
class SubtractInstruction : public BinaryInstruction<T, T, T> {

  public:


    SubtractInstruction();
    SubtractInstruction(const std::shared_ptr<BinaryCondition<T, T>>&);

    T operator()(const T&, const T&) const;
    void inverse(const T&, std::unordered_set<T>&) const;
};

template<class T>
class UnarySubtractInstruction : public UnaryInstruction<T, T> {

  protected:

    std::shared_ptr<BinaryCondition<T, T>> binary_condition;
    enum side_t acc_pos;
    T fixed_arg;
    T condition_arg;

  public:


    UnarySubtractInstruction();
    UnarySubtractInstruction(const std::shared_ptr<BinaryCondition<T, T>>&, const enum side_t&, const T&, const T&);

    bool has_condition() const;
    bool apply_condition(const T&) const;

    T operator()(const T&) const;
    void inverse(const T&, std::unordered_set<T>&) const;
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
    void inverse(const T&, std::unordered_set<T>&) const;
};

void get_instructions(std::vector<std::shared_ptr<UnaryInstruction<__int128, __int128>>>&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
}

void get_instructions(std::vector<std::shared_ptr<UnaryInstruction<__int128, __int128>>>& instruction_list){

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

      enum side_t acc_side = (arg1 == ACCUMULATOR ? side_t::LEFT : side_t::RIGHT);
      __int128 second_arg = (arg1 == ACCUMULATOR ? std::stoll(arg2) : std::stoll(arg1));
      __int128 condition_arg = std::stoll(num);

      std::shared_ptr<UnaryInstruction<__int128, __int128>> instruction;

      if (pm == PLUS){
        instruction = std::make_shared<UnaryAddInstruction<__int128>>(
                                                                        sub_condition,
                                                                        acc_side,
                                                                        second_arg,
                                                                        condition_arg
                                                                      );
      }
      else if (pm == MINUS){
        instruction = std::make_shared<UnarySubtractInstruction<__int128>>(
                                                                                sub_condition,
                                                                                acc_side,
                                                                                second_arg,
                                                                                condition_arg
                                                                                );
      }

      instruction_list.push_back(instruction);

    }//condition matched
    else{
      std::string arg1, pm, arg2;

      arg1 = no_cmatch[1];
      pm = no_cmatch[2];
      arg2 = no_cmatch[3];

      std::shared_ptr<BinaryCondition<__int128, __int128>> sub_condition = nullptr;

      enum side_t acc_side = (arg1 == ACCUMULATOR ? side_t::LEFT : side_t::RIGHT);
      __int128 second_arg = (arg1 == ACCUMULATOR ? std::stoll(arg2) : std::stoll(arg1));
      __int128 condition_arg = 0;

      std::shared_ptr<UnaryInstruction<__int128, __int128>> instruction;

      if (pm == PLUS){
        instruction = std::make_shared<UnaryAddInstruction<__int128>>(
                                                                        sub_condition,
                                                                        acc_side,
                                                                        second_arg,
                                                                        condition_arg
                                                                      );
      }
      else if (pm == MINUS){
        instruction = std::make_shared<UnarySubtractInstruction<__int128>>(
                                                                                sub_condition,
                                                                                acc_side,
                                                                                second_arg,
                                                                                condition_arg
                                                                                );
      }

      instruction_list.push_back(instruction);
    }

  }

}

__int128 solve(){

  std::vector<std::shared_ptr<UnaryInstruction<__int128, __int128>>> instruction_list;
  get_instructions(instruction_list);


  std::unordered_set<__int128> start_values;
  start_values.insert(ACC_START_VALUE);

  auto begin = instruction_list.rbegin();

  while (begin != instruction_list.rend()){

    std::unordered_set<__int128> new_possible_inputs;

    std::cout << static_cast<int>(std::distance(begin, instruction_list.rend())) << ", " << start_values.size() << "\n";

    for(const __int128& output : start_values){

      (*begin)->inverse(output, new_possible_inputs);
    }

    start_values = std::move(new_possible_inputs);

    begin++;
  }

  std::cout << "\n\n";

  return static_cast<__int128>(start_values.size());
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

template<class R, class... Args>
bool Instruction<R, Args...>::apply_condition(const Args&... args) const {
  if (this->condition.get() == nullptr) return true;
  else return ((*this->condition)(args...));
}

template<class R, class... Args>
bool Instruction<R, Args...>::has_condition() const {
  if (this->condition.get() == nullptr) return false;
  else return true;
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
UnaryAddInstruction<T>::UnaryAddInstruction() : UnaryInstruction<T, T>() {
}

template<class T>
UnaryAddInstruction<T>::UnaryAddInstruction(
                                                const std::shared_ptr<BinaryCondition<T, T>>& binary_condition,
                                                const enum side_t& acc_pos,
                                                const T& fixed_arg,
                                                const T& condition_arg
                                            ) : UnaryInstruction<T, T>(){
  this->binary_condition = binary_condition;
  this->acc_pos = acc_pos;
  this->fixed_arg = fixed_arg;
  this->condition_arg = condition_arg;
}

template<class T>
bool UnaryAddInstruction<T>::has_condition() const {
  return (this->binary_condition.get() != nullptr);
}

template<class T>
bool UnaryAddInstruction<T>::apply_condition(const T& acc) const {


  return ((*this->binary_condition)(acc, this->condition_arg));
}

template<class T>
T UnaryAddInstruction<T>::operator()(const T& acc) const {

  T left, right;

  if (this->acc_pos == side_t::LEFT){
    left = acc;
    right = this->fixed_arg;
  }
  else{
    left = this->fixed_arg;
    right = acc;
  }

  if (this->has_condition()){
    if (!this->apply_condition(acc)) return acc;
  }

  return (acc + fixed_arg);
}

template<class T>
void UnaryAddInstruction<T>::inverse(const T& output, std::unordered_set<T>& possible_inputs) const {

  T prev = (output - this->fixed_arg);

  if (this->has_condition()){
    if (this->apply_condition(prev)){
      possible_inputs.insert(prev);
    }

    if (!this->apply_condition(output)){
      possible_inputs.insert(output);
    }

  }
  else {
    possible_inputs.insert(prev);
  }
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
UnarySubtractInstruction<T>::UnarySubtractInstruction() : UnaryInstruction<T, T>() {
}

template<class T>
UnarySubtractInstruction<T>::UnarySubtractInstruction(
                                                const std::shared_ptr<BinaryCondition<T, T>>& binary_condition,
                                                const enum side_t& acc_pos,
                                                const T& fixed_arg,
                                                const T& condition_arg
                                            ) : UnaryInstruction<T, T>(){
  this->binary_condition = binary_condition;
  this->acc_pos = acc_pos;
  this->fixed_arg = fixed_arg;
  this->condition_arg = condition_arg;
}

template<class T>
bool UnarySubtractInstruction<T>::has_condition() const {
  return (this->binary_condition.get() != nullptr);
}

template<class T>
bool UnarySubtractInstruction<T>::apply_condition(const T& acc) const {

  return ((*this->binary_condition)(acc, this->condition_arg));
}

template<class T>
T UnarySubtractInstruction<T>::operator()(const T& acc) const {

  T left, right;

  if (this->acc_pos == side_t::LEFT){
    left = acc;
    right = this->fixed_arg;
  }
  else{
    left = this->fixed_arg;
    right = acc;
  }

  if (this->has_condition()){
    if (!this->apply_condition(acc)) return acc;
  }

  return (left - right);
}

template<class T>
void UnarySubtractInstruction<T>::inverse(const T& output, std::unordered_set<T>& possible_inputs) const {

  T prev;

  if (this->acc_pos == side_t::LEFT){
    prev = (output + this->fixed_arg);
  }
  else{
    prev = (this->fixed_arg - output);
  }

  if (this->has_condition()){
    if (this->apply_condition(prev)){
      possible_inputs.insert(prev);
    }

    if (!this->apply_condition(output)){
      possible_inputs.insert(output);
    }

  }
  else {
    possible_inputs.insert(prev);
  }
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

template<class T>
void AccumulatorInstruction<T>::inverse(const T& output, std::unordered_set<T>& possible_inputs) const {



}
