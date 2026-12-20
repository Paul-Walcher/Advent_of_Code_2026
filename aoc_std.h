/*
Header for aoc standard functions.
*/

#ifndef __AOC_STD__
#define __AOC_STD__

#include <string>
#include <algorithm>
#include <vector>
#include <functional>
#include <stdexcept>
#include <iterator>
#include <sstream>
#include <concepts>
#include <tuple>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <memory>
#include <algorithm>
#include <utility>
#include <limits>

namespace aoc{

  //DECLARATIONS

  template<class T, class number_t, class Identifier>
  class Grid2D;

  template<class number_t>
  struct pos_t;

  template<class T>
  class MinHeap;

  template<class T, class number_t>
  class Graph;

  //CONCEPTS


  template<class X, class T, class number_t>
  concept node_input_iterator_t = std::input_iterator<X> && std::same_as<std::iter_value_t<X>, typename Graph<T, number_t>::node_ptr_t>;

  template<class T, class I, class number_t, class X>
  concept node_output_iterator_t = std::output_iterator<I, X> && std::same_as<std::iter_value_t<X>, typename Graph<T, number_t>::node_ptr_t>;

  template<class X, class T, class number_t>
  concept value_node_map_t = (
                                std::same_as<X, std::map<T, typename Graph<T, number_t>::node_ptr_t>>
                                ||
                                std::same_as<X, std::unordered_map<T, typename Graph<T, number_t>::node_ptr_t>>
                              );

  template<class X, class T, class number_t>
  concept edge_list_initializer_t = (
                                      std::input_iterator<X>
                                      &&
                                      std::same_as<std::iter_value_t<X>, std::pair<typename Graph<T, number_t>::node_ptr_t, number_t>>
                                      );

  template<class X, class I, class T, class number_t>
  concept edge_list_receiver_t = (
                                      std::output_iterator<X, I>
                                      &&
                                      std::same_as<std::iter_value_t<X>, std::pair<typename Graph<T, number_t>::node_ptr_t, number_t>>
                                      );

  template<class X, class T, class number_t>
  concept graph_connection_initializer_t = (
                                  std::input_iterator<X>
                                  &&
                                  std::same_as< std::iter_value_t<X>, std::tuple<T, T, number_t> >
                                  );

  template<class X, class I, class T, class number_t>
  concept node_list_receiver_t = (
                                    std::output_iterator<X, I>
                                    &&
                                    std::same_as< std::iter_value_t<X>, std::shared_ptr<typename Graph<T, number_t>::Node >>
                                  );

  template<class X, class T, class number_t>
  concept node_id_iterator_t = (
                                  std::input_or_output_iterator<X>
                                  &&
                                  std::same_as<std::iter_value_t<X>, T>
                                  );

  template<class X, class K, class V>
  concept any_map_t = (
                          std::same_as<X, std::unordered_map<K, V>>
                          ||
                          std::same_as<X, std::map<K, V>>
                        );

  template<class C>
  concept IsContainer =   (
                            requires (
                                        C container
                                      ){
                                        { container.begin() } -> std::same_as<typename C::iterator>;
                                        { container.end() } -> std::same_as<typename C::iterator>;
                                      }
                            );

  template<class Container>
  concept InsertContainer = (

                              IsContainer<Container>
                              &&
                              requires
                                (
                                  Container container,
                                  typename Container::const_iterator citerator,
                                  const typename Container::value_type& vt
                                ) {
                                  container.insert(citerator, vt);
                              }
                              );


  //DECLARATIONS


  template<class T, class number_t = long long int, class Identifier = number_t>
  class Grid2D{

    public:

      typedef T value_type;
      typedef number_t coord_t;
      typedef Identifier identifier_t;
      typedef std::vector<std::vector<T>> grid_t;

      typedef std::function<identifier_t(const Grid2D<T, number_t, identifier_t>&)> to_id_function_t;
      typedef std::function<void(Grid2D<T, number_t, identifier_t>&, const identifier_t&)> from_id_function_t;

    protected:

      bool id_functions_set = false;

      to_id_function_t to_id_function;
      from_id_function_t from_id_function;

    public:

      grid_t grid;

      Grid2D();
      Grid2D(const grid_t&);
      Grid2D(const std::function<T(number_t, number_t)>&, const std::vector<number_t>&);

      //copy constructor
      Grid2D(const Grid2D<T, number_t, identifier_t>&) = default;

      //general functions

      number_t height() const;
      number_t width(const number_t) const;
      //returns the width of the row of the given number

      //standard id function for char
      //standard id function for numeric content
      virtual identifier_t to_id() const;
      virtual void from_id(const identifier_t&);

      virtual std::tuple<to_id_function_t, from_id_function_t> set_id_functions(const to_id_function_t&, const from_id_function_t&);

      template<class diff_number_t>
      bool inside(const struct pos_t<diff_number_t>&) const;
      //if the position is inside the grid
      bool inside(const number_t) const;
      //if the tile is inside the grid

      template<class diff_number_t>
      number_t as_tile(const struct pos_t<diff_number_t>&) const;
      //transforms a position into a tile
      struct pos_t<number_t> to_pos(const number_t) const;
      //transforms a tile into a position
      number_t max_tile() const;
      //the maximum value for a tile
      template<class diff_number_t>
      number_t move_right(struct pos_t<diff_number_t>&, number_t) const;
      //moves the tile right by the given number.
      //right on the current row, if it reaches the end it goes to the next line
      //Modifies the given position, and returns the new tile it lands on
      //If the position that was reached is invalid, an error is raised
      template<class diff_number_t>
      number_t move_left(struct pos_t<diff_number_t>&, number_t) const;
      //moves the tile left by the given number.
      //right on the current row, if it reaches the end it goes to the next line
      //Modifies the given position, and returns the new tile it lands on
      //If the position that was reached is invalid, an error is raised
      void clear();
      //empties the grid
      bool empty() const;
      //returns if the grid is empty

      //replacing
      number_t replace(const T&, const T&, number_t);
      number_t replace_all(const T&, const T&);
      //returns the number of replaced elements

      //access operators

      template<class diff_number_t>
      const T& at_tile(const diff_number_t) const;

      template<class diff_number_t>
      const std::vector<T>& operator[](const diff_number_t) const;

      template<class diff_number_t>
      const T& operator[](const struct pos_t<diff_number_t>&) const;

      template<class diff_number_t>
      T& at_tile(const diff_number_t);

      template<class diff_number_t>
      std::vector<T>& operator[](const diff_number_t);

      template<class diff_number_t>
      T& operator[](const struct pos_t<diff_number_t>&);

      //adding rows
      Grid2D<T, number_t, identifier_t>& operator<<(const std::vector<T>&);
      Grid2D<T, number_t, identifier_t>& operator<<(const std::string&) requires std::same_as<T, char>;

      Grid2D<T, number_t, identifier_t>& operator=(const Grid2D<T, number_t, identifier_t>&) = default;


  };

  //Grid derivations
  template<class number_t>
  class CharGrid2D : public Grid2D<char, number_t, std::string> {

    protected:

      static std::string default_to_id(const Grid2D<char, number_t, std::string>&);
      static void default_from_id(Grid2D<char, number_t, std::string>&, const std::string&);

    public:

      CharGrid2D();
      CharGrid2D(const typename Grid2D<char, number_t, std::string>::grid_t&);
      CharGrid2D(const std::function<char(number_t, number_t)>&, const std::vector<number_t>&);

      std::tuple<
                typename Grid2D<char, number_t, std::string>::to_id_function_t,
                typename Grid2D<char, number_t, std::string>::from_id_function_t
                >
      set_id_functions_to_default();

  };

  template<class number_t = long long int>
  struct pos_t{

    typedef number_t value_type;

    number_t x = 0;
    number_t y = 0;

    //general functions

    template<class diff_number_t>
    struct pos_t<diff_number_t> as_type() const;

    //comparisons

    bool operator<(const struct pos_t<number_t>&) const;
    bool operator<=(const struct pos_t<number_t>&) const;
    bool operator>(const struct pos_t<number_t>&) const;
    bool operator>=(const struct pos_t<number_t>&) const;
    bool operator==(const struct pos_t<number_t>&) const;
    bool operator!=(const struct pos_t<number_t>&) const;

    //arithmetic

    struct pos_t<number_t> operator-() const;
    struct pos_t<number_t> operator-(const struct pos_t<number_t>&) const;
    struct pos_t<number_t>& operator-=(const struct pos_t<number_t>&);
    struct pos_t<number_t> operator+(const struct pos_t<number_t>&) const;
    struct pos_t<number_t>& operator+=(const struct pos_t<number_t>&);

  };



  template<class T> //T requires a default constructor
  class MinHeap{

    protected:

      unsigned int capacity_increase = 1U;
      //the amount of new capacity if it runs out
      unsigned int heapsize = 0;

      std::vector<T> elements;
      std::function<bool(const T&, const T&)> cmp = [](const T& a, const T& b){return a < b;};

      void swap(unsigned int, unsigned int);

      void decrease_capacity();
      void increase_capacity();

      unsigned int parent(unsigned int);
      unsigned int left_child(unsigned int);
      unsigned int right_child(unsigned int);

      template<class X>
      friend std::string to_string(const MinHeap<X>&);

    public:

      MinHeap();
      MinHeap(const std::function<bool(const T&, const T&)>&);
      //copy constructor
      MinHeap(const MinHeap<T>&) = default;

      template<class iterator_t>
      MinHeap(iterator_t, iterator_t);

      template<class iterator_t>
      MinHeap(
                iterator_t,
                iterator_t,
                const std::function<bool(const T&, const T&)>&
              );

      void insert(const T& element);
      T pop();

      unsigned int capacity() const;
      unsigned int size() const;

      void set_compare_function(const std::function<bool(const T&, const T&)>&);

      void clear();
      //empties the min heap
      bool empty() const;
      //if the min heap is empty

      //operator=
      MinHeap<T>& operator=(const MinHeap<T>&) = default;

  };

  //=====================
  // GRAPH
  //=====================
  template<class T, class number_t = long long int>
  class Graph{

    public:

      class A_STAR;

    protected:

      class Node;

    public:

      typedef T value_type;
      typedef number_t distance_t;

      using node_t = Node;
      using node_ptr_t = std::shared_ptr<Node>;
      using const_node_ptr_t = std::shared_ptr<const Node>;

      typedef std::tuple<T, T, number_t> edge_t;

    protected:

      class Node : public std::enable_shared_from_this<Node> {

        protected:

          Graph* parent = nullptr;

          bool add_directed_edge(const std::shared_ptr<Node>&, number_t);
          bool add_undirected_edge(const std::shared_ptr<Node>&, number_t);
          //If any of these two functions return true, a existing connection was overwritten
          bool remove_directed_edge(const std::shared_ptr<Node>&);
          bool remove_undirected_edge(const std::shared_ptr<Node>&);
          //returns true if a connection existed and the connection was removed

          friend class Graph;

          template<class X, class diff_number_t>
          friend class Graph<X, diff_number_t>::A_STAR;

          template<class X, class diff_number_t>
          friend std::string to_string(const typename Graph<X, diff_number_t>::Node&);

        public:

          T id;
          std::unordered_map<std::shared_ptr<Node>, number_t> edges;

          Node(Graph&);
          Node(Graph&, const T&);

          template<edge_list_initializer_t<T, number_t> iterator_t>
          Node(Graph&, const T&, iterator_t, iterator_t);

          Node(const Node&) = delete;
          Node& operator=(const Node&) = delete;

          bool connected(const std::shared_ptr<Node>&) const;
          number_t distance(const std::shared_ptr<Node>&) const;

          const T& get_id() const;

          template<any_map_t<typename Graph::node_ptr_t, number_t> map_t>
          void get_edges(map_t&);
          //takes a unordered map and returns the edges
          //iterator should be of type map or unordered map<std::shared_ptr<const Node>, number_t>

          //shared from this
          std::shared_ptr<Node> get_shared_ptr();
          std::shared_ptr<const Node> get_shared_ptr() const;

      };

      //inner vars

    protected:

      std::unordered_map<T, std::shared_ptr<Node>> nodes;
      //maps the hash to the node

      std::vector<std::tuple<node_ptr_t, node_ptr_t, number_t>> remove_node(const const_node_ptr_t&);

      number_t distance(const std::shared_ptr<Node>&, const std::shared_ptr<Node>&) const;
      bool connected(const std::shared_ptr<Node>&, const std::shared_ptr<Node>&) const;

      bool add_directed_edge(const std::shared_ptr<Node>&, const std::shared_ptr<Node>&, number_t);
      bool add_undirected_edge(const std::shared_ptr<Node>&, const std::shared_ptr<Node>&, number_t);
      //If any of these two functions return true, a existing connection was overwritten
      bool remove_directed_edge(const std::shared_ptr<Node>&, const std::shared_ptr<Node>&);
      bool remove_undirected_edge(const std::shared_ptr<Node>&, const std::shared_ptr<Node>&);

      bool contains_node(const std::shared_ptr<Node>&) const;

      template<class X, class diff_number_t>
      friend std::string to_string(const Graph<X, diff_number_t>&);

      template<class X, class diff_number_t>
      friend std::string to_string(const typename Graph<X, diff_number_t>::Node&);

    public:

      Graph();

      template<node_id_iterator_t<T, number_t> node_iterator_t>
      Graph(node_iterator_t, node_iterator_t);

      template<node_id_iterator_t<T, number_t> node_iterator_t, graph_connection_initializer_t<T, number_t> connection_iterator_t>
      Graph(node_iterator_t, node_iterator_t, connection_iterator_t, connection_iterator_t);

      Graph(const Graph&) = default;

      template<class I, node_list_receiver_t<I, T, number_t> iterator_t>
      void get_nodes(iterator_t, iterator_t);
      //needs to be an iterator from container<std::shared_ptr<const Node>>

      std::shared_ptr<Node> create_node(const T&);

      template<edge_list_initializer_t<T, number_t> iterator_t>
      std::shared_ptr<Node> create_node(const T&, iterator_t, iterator_t);
      //iterator is either container<map/unordered map<shared_ptr<const Node>, number_t>>::iterator or container<const T&, number_t>::iterator

      std::vector<edge_t> remove_node(const T&);
      //returns the list of edges removed in the process
      bool connected(const T&, const T&) const;
      //checks if two nodes are connected
      number_t distance(const T&, const T&) const;

      bool add_directed_edge(const T&, const T&, number_t);
      bool add_undirected_edge(const T&, const T&, number_t);
      //If any of these two functions return true, a existing connection was overwritten
      bool remove_directed_edge(const T&, const T&);
      bool remove_undirected_edge(const T&, const T&);

      //should be of type container<std::shared_ptr<const Node>>::iterator

      std::shared_ptr<Node> get_node(const T&) const;

      bool contains_node(const T&) const;

      number_t size() const;

      void clear(); //empties the graph

      template<any_map_t<T, number_t> map_t>
      void get_connection_matrix(std::vector<std::vector<number_t>>&, map_t&) const;
      //returns the connection matrix, and a mapping mapping ids to indices

      Graph& operator=(const Graph&) = default;

      //graph algorithms

      class A_STAR{

        public:

          class NodeWrapper;

          using node_wrapper_t = NodeWrapper;

        protected:

          std::function<number_t(const const_node_ptr_t&, const const_node_ptr_t&)> heuristic;

        public:

          class NodeWrapper{

            public:
              node_ptr_t parent = nullptr;
              number_t min_dist_from_startnode = std::numeric_limits<number_t>::max();
              node_ptr_t node = nullptr;

              NodeWrapper();
              NodeWrapper(const node_ptr_t&);

              bool operator<(const NodeWrapper&) const;

          };

          A_STAR(const std::function<number_t(const const_node_ptr_t&, const const_node_ptr_t&)>&);

          std::tuple<number_t, std::vector<T>> operator()(const node_ptr_t&, const node_ptr_t&);


      };
  };

  //=====================
  // SORTING & INSERTING
  //=====================

  template<class T, class iterator_t>
  iterator_t bisect_left(const iterator_t&, const iterator_t&, const T&) requires (std::same_as<std::iter_value_t<iterator_t>, T>);
  //returns the iterator position where to insert T, i.e. if it is the result, *(it-1) < T <= *(it)

  template<class T, class iterator_t>
  iterator_t bisect_right(const iterator_t&, const iterator_t&, const T&) requires (std::same_as<std::iter_value_t<iterator_t>, T>);
  //returns the iterator position one after the insertion pos for T, i.e. if it is the result, *(it-1) <= T < *(it)

  template<InsertContainer container_t>
  typename container_t::iterator insert_sorted(container_t&, const typename container_t::value_type&);

  //=====================
  // GENERAL FUNCTIONS
  //=====================

  std::string __int128_to_string(__int128 value);

  template<class number_t>
  number_t manhattan(const struct pos_t<number_t>&, const struct pos_t<number_t>&);


  template<class number_t, class Identifier>
  std::string to_string(const Grid2D<char, number_t, Identifier>&);

  template<class any_number_t, class number_t ,class Identifier>
  std::string to_string(const Grid2D<any_number_t, number_t, Identifier>&);


  template<class number_t>
  std::string to_string(const struct pos_t<number_t>&);

  std::string to_string(__int128 value);

  template<class T>
  std::string to_string(const MinHeap<T>&);

  template<class T, class number_t>
  std::string to_string(const Graph<T, number_t>&);

  template<class T, class number_t>
  std::string to_string(const typename Graph<T, number_t>::Node&);

  template<class iterator_t>
  std::string to_string(
                        const iterator_t&,
                        const iterator_t&,
                        const std::function<std::string(const std::iter_value_t<iterator_t>&)>&
                        = [](const std::iter_value_t<iterator_t>& v){return std::to_string(v) + " ";}
                      );

  template<IsContainer<> container_t>
  std::string to_string(
                        const container_t&,
                        const std::function<std::string(const typename container_t::value_type&)>&
                        = [](const typename container_t::value_type& v){return std::to_string(v) + " ";}
                        );

  size_t combine_hash(const size_t&, const size_t&);

}


template<>
template<class number_t>
struct std::hash<struct aoc::pos_t<number_t>>;

template<class T, class number_t, class Identifier>
std::ostream& operator<<(std::ostream&, const aoc::Grid2D<T, number_t, Identifier>&);

template<class number_t>
std::ostream& operator<<(std::ostream&, const aoc::CharGrid2D<number_t>&);

template<class number_t>
std::ostream& operator<<(std::ostream&, const struct aoc::pos_t<number_t>&);

template<class T>
std::ostream& operator<<(std::ostream&, const aoc::MinHeap<T>&);

template<class T, class number_t>
std::ostream& operator<<(std::ostream&, const aoc::Graph<T, number_t>&);


#include "aoc_std.tpp"
#include "min_heap.tpp"
#include "graph.tpp"

#endif
