#include <iostream>
#include <deque>
#include <vector>

#include "../aoc_std.h"

using aoc::Grid2D;
using aoc::pos_t;
using aoc::MinHeap;
using aoc::Graph;

using distance_t = long long int;

template<class T>
using node_t = typename Graph<T, distance_t>::node_t;


void get_input(std::vector<Grid2D<char>>&);
__int128 solve();

int main(int argc, char** argv){

  std::cout << aoc::to_string(solve()) << "\n";

  return 0;
}

void get_input(std::vector<Grid2D<char>>& grids){


}

__int128 solve(){

  std::vector<Grid2D<char>> grids;

  Graph<int> G;

  std::vector<int> nodes = {0, 1, 2, 3, 4, 5, 6, 7};

  for (const int& n : nodes){

    G.create_node(n);

  }

  G.add_directed_edge(0, 3, 1LL);
  G.add_undirected_edge(6, 7, 10LL);

  std::vector<std::vector<Graph<int>::distance_t>> matrix;
  std::map<int, Graph<int>::distance_t> mapping;

  G.get_connection_matrix(matrix, mapping);

  for (const std::vector<Graph<int>::distance_t>& row : matrix){
    for (const Graph<int>::distance_t& d : row){
      std::cout << std::to_string(d) << "   ";
    }
    std::cout << "\n";
  }

  return 0;
}
