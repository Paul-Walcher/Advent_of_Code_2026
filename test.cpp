#include <iostream>

int main(int argc, char** argv){

  int s = 0;
  std::cin >> s;

  int* arr = new int[s](0);

  for (int i = 0; i < s; i++)  arr[i] = i;
  for(int i = 0; i < s; i++) std::cout << arr[i] << ", ";
  std::cout << "\n";

  delete [] arr;

  return 0;
}
