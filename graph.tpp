
#include "aoc_std.h"

namespace aoc{

  template<class T, class number_t>
  Graph<T, number_t>::Node::Node(Graph& g){
    parent = &g;
  }

  template<class T, class number_t>
  Graph<T, number_t>::Node::Node(Graph& g, const T& given_id){

    parent = &g;
    id = given_id;
  }

  template<class T, class number_t>
  template<edge_list_initializer_t<T, number_t> iterator_t>
  Graph<T, number_t>::Node::Node(Graph& g, const T& given_id, iterator_t begin, iterator_t end){

    parent = &g;

    id = given_id;

    while (begin != end){

      const std::pair<typename Graph<T, number_t>::node_ptr_t, number_t>& connection = (*begin);

      edges[connection.first] = connection.second;

      begin++;
    }

  }//Node::Node

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::connected(const typename Graph<T, number_t>::node_ptr_t& nptr) const{
    return edges.contains(nptr);
  }//connected

  template<class T, class number_t>
  number_t Graph<T, number_t>::Node::distance(const typename Graph<T, number_t>::node_ptr_t& nptr) const{

    if (connected(nptr)) return edges.at(nptr);
    else return std::numeric_limits<number_t>::max();
  }

  template<class T, class number_t>
  const T& Graph<T, number_t>::Node::get_id() const{
    return id;
  }

  template<class T, class number_t>
  template<any_map_t<typename Graph<T, number_t>::node_ptr_t, number_t> map_t>
  void Graph<T, number_t>::Node::get_edges(map_t& mp) {

    mp.clear();

    auto begin = edges.begin();
    auto end = edges.end();

    while (begin != end){

      mp[begin->first] = begin->second;

      begin++;
    }

  }//get edges

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::add_directed_edge(const typename Graph<T, number_t>::node_ptr_t& nptr, number_t dist){

    bool edge_overwritten = edges.contains(nptr);

    edges[nptr] = dist;

    return edge_overwritten;
  }//add_directed_edge

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::add_undirected_edge(const typename Graph<T, number_t>::node_ptr_t& nptr, number_t dist){

    bool this_overwritten = add_directed_edge(nptr, dist);
    bool other_overwritten = nptr->add_directed_edge(get_shared_ptr(), dist);

    return (this_overwritten || other_overwritten);
  }//add_undirected_edge

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::remove_directed_edge(const typename Graph<T, number_t>::node_ptr_t& nptr){

    if (!connected(nptr)) return false;

    edges.erase(edges.find(nptr));
    return true;

  }//remove directed edge

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::remove_undirected_edge(const typename Graph<T, number_t>::node_ptr_t& nptr){

    bool this_successful = remove_directed_edge(nptr);
    bool other_successful = nptr->remove_directed_edge(get_shared_ptr());


    return (this_successful || other_successful);

  }//remove undirected edge

  //shared ptr
  template<class T, class number_t>
  typename Graph<T, number_t>::node_ptr_t Graph<T, number_t>::Node::get_shared_ptr(){
    return this->shared_from_this();
  }

  template<class T, class number_t>
  std::shared_ptr<const typename Graph<T, number_t>::Node> Graph<T, number_t>::Node::get_shared_ptr() const {
    return this->shared_from_this();
  }


  //GRAPH
  template<class T, class number_t>
  Graph<T, number_t>::Graph(){}

  template<class T, class number_t>
  template<node_id_iterator_t<T, number_t> node_iterator_t>
  Graph<T, number_t>::Graph(node_iterator_t node_begin, node_iterator_t node_end){

    while (node_begin != node_end){

      create_node((*node_begin));

      node_begin++;
    }

  }

  template<class T, class number_t>
  template<node_id_iterator_t<T, number_t> node_iterator_t, graph_connection_initializer_t<T, number_t> connection_iterator_t>
  Graph<T, number_t>::Graph(node_iterator_t node_begin, node_iterator_t node_end, connection_iterator_t connection_begin, connection_iterator_t connection_end){

    while (node_begin != node_end){

      create_node((*node_begin));

      node_begin++;
    }

    while (connection_begin != connection_end){

      add_directed_edge(std::get<0>((*connection_begin)), std::get<1>((*connection_begin)), std::get<2>((*connection_begin)));

      connection_begin++;
    }

  }//Graph constructors

  template<class T, class number_t>
  template<class I, node_list_receiver_t<I, T, number_t> iterator_t>
  void Graph<T, number_t>::get_nodes(iterator_t begin, iterator_t end){

    typename std::unordered_map<T, typename Graph<T, number_t>::node_ptr_t>::iterator nodes_begin = nodes.begin();
    typename std::unordered_map<T, typename Graph<T, number_t>::node_ptr_t>::iterator nodes_end = nodes.end();

    while (begin != end && nodes_begin != nodes_end){

      (*begin) = (*nodes_begin);

      begin++;
      nodes_begin++;
    }

  }//get nodes

  template<class T, class number_t>
  typename Graph<T, number_t>::node_ptr_t Graph<T, number_t>::create_node(const T& id){

    typename Graph<T, number_t>::node_ptr_t ptr = std::make_shared<typename Graph<T, number_t>::Node>((*this), id);

    nodes[id] = ptr;
    return ptr;
  }

  template<class T, class number_t>
  template<edge_list_initializer_t<T, number_t> iterator_t>
  typename Graph<T, number_t>::node_ptr_t Graph<T, number_t>::create_node(const T& id, iterator_t begin, iterator_t end){

    typename Graph<T, number_t>::node_ptr_t ptr = std::make_shared<typename Graph<T, number_t>::Node>((*this), id, begin, end);

    nodes[id] = ptr;
    return ptr;
  }//create node

  template<class T, class number_t>
  std::vector<
                std::tuple<
                    typename Graph<T, number_t>::node_ptr_t,
                    typename Graph<T, number_t>::node_ptr_t,
                    number_t>

                > Graph<T, number_t>::remove_node(const T& id){

    typename Graph<T, number_t>::node_ptr_t node = nodes[id];

    std::vector<
                  std::tuple<
                      typename Graph<T, number_t>::node_ptr_t,
                      typename Graph<T, number_t>::node_ptr_t,
                      number_t>

                  > removed_edges;

    for (const auto& edge : node->edges){

      removed_edges.push_back( std::make_tuple(node, edge.first, edge.second) );

    }

    //removing other nodes
    for (const auto& id_to_node : nodes){

      typename Graph<T, number_t>::node_ptr_t other_node = id_to_node.second;

      if (other_node->edges.contains(node)){

        removed_edges.push_back( std::make_tuple(other_node, node, other_node->edges[node]) );
        other_node->remove_directed_edge(node);

      }

    }

    nodes.erase(nodes.find(id));

    return removed_edges;
  }

  template<class T, class number_t>
  std::vector<
                std::tuple<
                    typename Graph<T, number_t>::node_ptr_t,
                    typename Graph<T, number_t>::node_ptr_t,
                    number_t>

                > Graph<T, number_t>::remove_node(const const_node_ptr_t& node){

      std::vector<
                    std::tuple<
                        typename Graph<T, number_t>::node_ptr_t,
                        typename Graph<T, number_t>::node_ptr_t,
                        number_t>

                    > removed_edges;

      for (const auto& edge : node->edges){

        removed_edges.push_back( std::make_tuple(node, edge.first, edge.second) );

      }

      //removing other nodes
      for (const auto& id_to_node : nodes){

        typename Graph<T, number_t>::node_ptr_t other_node = id_to_node.second;

        if (other_node->edges.contains(node)){

          removed_edges.push_back( std::make_tuple(other_node, node, other_node->edges[node]) );
          other_node->remove_directed_edge(node);

        }

      }

      nodes.erase(nodes.find(node->id));

      return removed_edges;


  }


  template<class T, class number_t>
  bool Graph<T, number_t>::connected(const typename Graph<T, number_t>::node_ptr_t& n1, const typename Graph<T, number_t>::node_ptr_t& n2) const{

    if (!contains_node(n1) || !contains_node(n2)) return false;

    return (n1->connected(n2));
  }
  template<class T, class number_t>
  bool Graph<T, number_t>::connected(const T& id1, const T& id2) const {

    if (!contains_node(id1) || !contains_node(id2)) return false;

    typename Graph<T, number_t>::node_ptr_t n1 = nodes.at(id1);
    typename Graph<T, number_t>::node_ptr_t n2 = nodes.at(id2);

    return connected(n1, n2);
  }//connected

  template<class T, class number_t>
  number_t Graph<T, number_t>::distance(const typename Graph<T, number_t>::node_ptr_t& n1, const typename Graph<T, number_t>::node_ptr_t& n2) const{

    //if the connection does not exist max val is returned
    return (n1->distance(n2));
  }

  template<class T, class number_t>
  number_t Graph<T, number_t>::distance(const T& id1, const T& id2) const {

    typename Graph<T, number_t>::node_ptr_t n1 = nodes.at(id1);
    typename Graph<T, number_t>::node_ptr_t n2 = nodes.at(id2);

    return distance(n1, n2);
  }//distance

  template<class T, class number_t>
  bool Graph<T, number_t>::add_directed_edge(const typename Graph<T, number_t>::node_ptr_t& n1, const typename Graph<T, number_t>::node_ptr_t& n2, number_t dist) {

    if (!contains_node(n1) || !contains_node(n2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    return (n1->add_directed_edge(n2, dist));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::add_directed_edge(const T& id1, const T& id2, number_t dist) {

    if (!contains_node(id1) || !contains_node(id2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    typename Graph<T, number_t>::node_ptr_t n1 = nodes.at(id1);
    typename Graph<T, number_t>::node_ptr_t n2 = nodes.at(id2);

    return (n1->add_directed_edge(n2, dist));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::add_undirected_edge(const typename Graph<T, number_t>::node_ptr_t& n1, const typename Graph<T, number_t>::node_ptr_t& n2, number_t dist) {

    if (!contains_node(n1) || !contains_node(n2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    return (n1->add_undirected_edge(n2, dist));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::add_undirected_edge(const T& id1, const T& id2, number_t dist) {

    if (!contains_node(id1) || !contains_node(id2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    typename Graph<T, number_t>::node_ptr_t n1 = nodes.at(id1);
    typename Graph<T, number_t>::node_ptr_t n2 = nodes.at(id2);

    return (n1->add_undirected_edge(n2, dist));
  }//add edges

  template<class T, class number_t>
  bool Graph<T, number_t>::remove_directed_edge(const typename Graph<T, number_t>::node_ptr_t& n1, const typename Graph<T, number_t>::node_ptr_t& n2) {

    if (!contains_node(n1) || !contains_node(n2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    return (n1->remove_directed_edge(n2));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::remove_directed_edge(const T& id1, const T& id2) {

    if (!contains_node(id1) || !contains_node(id2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    typename Graph<T, number_t>::node_ptr_t n1 = nodes.at(id1);
    typename Graph<T, number_t>::node_ptr_t n2 = nodes.at(id2);

    return (n1->remove_directed_edge(n2));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::remove_undirected_edge(const typename Graph<T, number_t>::node_ptr_t& n1, const typename Graph<T, number_t>::node_ptr_t& n2) {

    if (!contains_node(n1) || !contains_node(n2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    return (n1->remove_undirected_edge(n2));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::remove_undirected_edge(const T& id1, const T& id2) {

    if (!contains_node(id1) || !contains_node(id2)) throw std::runtime_error("One or both of the nodes are not inside this graph!");

    typename Graph<T, number_t>::node_ptr_t n1 = nodes.at(id1);
    typename Graph<T, number_t>::node_ptr_t n2 = nodes.at(id2);

    return (n1->remove_undirected_edge(n2));
  }//remove edges

  template<class T, class number_t>
  typename Graph<T, number_t>::node_ptr_t Graph<T, number_t>::get_node(const T& id) const {

    if (!contains_node(id)) throw std::runtime_error("Tried to access non-existent node!");
    return (nodes.at(id));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::contains_node(const typename Graph<T, number_t>::node_ptr_t& node) const {
    return ((node->parent) == const_cast<Graph*>(this));
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::contains_node(const T& id) const {
    return nodes.contains(id);
  }

  template<class T, class number_t>
  number_t Graph<T, number_t>::size() const {
    return nodes.size();
  }

  template<class T, class number_t>
  template<any_map_t<T, number_t> map_t>
  void Graph<T, number_t>::get_connection_matrix(std::vector<std::vector<number_t>>& matrix, map_t& id_map) const {

    matrix.clear();
    id_map.clear();

    auto begin = nodes.begin();
    auto end = nodes.end();

    number_t idx = 0;
    number_t msize = nodes.size();
    number_t MAX = std::numeric_limits<number_t>::max();

    std::unordered_map<std::shared_ptr<const typename Graph<T, number_t>::Node>, number_t> node_to_idx;

    //initializing
    while (begin != end){

      std::vector<number_t> connections(msize, MAX);
      matrix.push_back(connections);

      const T& id = (begin->first);
      const typename Graph<T, number_t>::node_ptr_t& ptr = (begin->second);

      id_map[id] = id;
      node_to_idx[ptr] = idx;

      idx++;
      begin++;
    }

    begin = nodes.begin();
    idx = 0;

    while (begin != end){

      const T& id = (begin->first);
      const typename Graph<T, number_t>::node_ptr_t& ptr = (begin->second);

      std::unordered_map<typename Graph<T, number_t>::node_ptr_t, number_t> edge_map;
      ptr->get_edges(edge_map);

      number_t current_idx = node_to_idx[ptr];

      matrix[current_idx][current_idx] = 0;

      for (const auto& edge : edge_map){

        const typename Graph<T, number_t>::node_ptr_t& target_ptr = (edge.first);
        const number_t& dist = (edge.second);

        number_t target_idx = node_to_idx[target_ptr];

        matrix[current_idx][target_idx] = dist;

      }

      begin++;
      idx++;
    }

  }


  //A STAR
  //=========================
  //=========================

  template<class T, class number_t>
  Graph<T, number_t>::A_STAR::NodeWrapper::NodeWrapper(){}

  template<class T, class number_t>
  Graph<T, number_t>::A_STAR::NodeWrapper::NodeWrapper(const typename Graph<T, number_t>::node_ptr_t& given_node){
    node = given_node;
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::A_STAR::NodeWrapper::operator<(const typename Graph<T, number_t>::A_STAR::node_wrapper_t& other) const {
    return (node < other.node);
  }

  template<class T, class number_t>
  Graph<T, number_t>::A_STAR::A_STAR(
                                      const std::function<number_t(
                                            const typename Graph<T, number_t>::const_node_ptr_t&,
                                            const typename Graph<T, number_t>::const_node_ptr_t&)>& dist_heuristic
                                    ){

        heuristic = dist_heuristic;
  }

  template<class T, class number_t>
  std::tuple<number_t, std::vector<T>> Graph<T, number_t>::A_STAR::operator()(
                                      const typename Graph<T, number_t>::node_ptr_t& start_node,
                                      const typename Graph<T, number_t>::node_ptr_t& end_node
                                    ){

    number_t min_distance = std::numeric_limits<number_t>::max();
    std::vector<T> path;

    if (start_node == end_node){
      min_distance = 0;
      path.push_back(start_node->id);
      return std::make_tuple(min_distance, path);
    }

    std::function<bool(
                  const typename Graph<T, number_t>::A_STAR::node_wrapper_t&,
                  const typename Graph<T, number_t>::A_STAR::node_wrapper_t&)
                  >
    compare_function =

                  [&](
                  const typename Graph<T, number_t>::A_STAR::node_wrapper_t& nw1,
                  const typename Graph<T, number_t>::A_STAR::node_wrapper_t& nw2){

                    number_t f1 = nw1.min_dist_from_startnode + heuristic(nw1.node, end_node);
                    number_t f2 = nw2.min_dist_from_startnode + heuristic(nw2.node, end_node);

                    return (f1 < f2);
                  };

    std::map<
              typename Graph<T, number_t>::node_ptr_t,
              typename Graph<T, number_t>::A_STAR::node_wrapper_t
              > visited_nodes;

    MinHeap<typename Graph<T, number_t>::A_STAR::node_wrapper_t> unvisited_nodes(compare_function);

    typename Graph<T, number_t>::A_STAR::node_wrapper_t start_node_wrapped(start_node);
    start_node_wrapped.min_dist_from_startnode = 0;

    unvisited_nodes.insert(start_node_wrapped);

    typename Graph<T, number_t>::A_STAR::node_wrapper_t current_node;

    while (unvisited_nodes.size() > 0){

      current_node = unvisited_nodes.pop();


      if (current_node.node == end_node) break;
      if (visited_nodes.contains(current_node.node)) continue;

      //adding other tiles
      std::unordered_map<typename Graph<T, number_t>::node_ptr_t, number_t> edges;

      current_node.node->get_edges(edges);
      for(const auto& edge : edges){


        typename Graph<T, number_t>::node_ptr_t edge_node = edge.first;
        number_t dist = edge.second;

        if (edge_node == current_node.node) continue;

        if (visited_nodes.contains(edge_node)){

          typename Graph<T, number_t>::A_STAR::node_wrapper_t edge_node_wrapped = visited_nodes[edge_node];

          if ((current_node.min_dist_from_startnode + dist) < edge_node_wrapped.min_dist_from_startnode){

            edge_node_wrapped.parent = current_node.node;
            edge_node_wrapped.min_dist_from_startnode = current_node.min_dist_from_startnode + dist;


            visited_nodes.erase(visited_nodes.find(edge_node));
            unvisited_nodes.insert(edge_node_wrapped);

          }

        }
        else{

          typename Graph<T, number_t>::A_STAR::node_wrapper_t edge_node_wrapped(edge_node);
          edge_node_wrapped.parent = current_node.node;
          edge_node_wrapped.min_dist_from_startnode = current_node.min_dist_from_startnode + dist;

          unvisited_nodes.insert(edge_node_wrapped);

        }

      }//edges



      visited_nodes[current_node.node] = current_node;

    }


    //checking if end was found
    if (current_node.node != end_node){
      min_distance = std::numeric_limits<number_t>::max();
      path.clear();

      return std::make_tuple(min_distance, path);
    }

    //reconstructing the path

    min_distance = current_node.min_dist_from_startnode;

    while (static_cast<bool>(current_node.parent)){

      path.push_back(current_node.node->id);
      current_node = visited_nodes[current_node.parent];

    }

    std::reverse(path.begin(), path.end());

    return std::make_tuple(min_distance, path);
  }


  template<class T, class number_t>
  std::string to_string(const typename Graph<T, number_t>::Node& node){

    std::stringstream nstream;

    nstream << "ID: " << node.id << "\n\n";
    nstream << "Connections: " << "\n";
    nstream << "------------" << "\n\n";

    for(const auto& connection : node.edges){

      nstream << node.id << " -> " << connection.first->id << " : " << connection.second << "\n";

    }

    return nstream.str();
  }

  template<class T, class number_t>
  std::string to_string(const Graph<T, number_t>& graph){

    std::stringstream gstream;

    for (const auto& p : graph.nodes){

      gstream << to_string<T, number_t>(*p.second) << "\n\n";

    }

    return gstream.str();
  }

}

template<class T, class number_t>
std::ostream& operator<<(std::ostream& cout, const aoc::Graph<T, number_t>& graph){

  cout << aoc::to_string(graph);
  return cout;
}

template<class T, class number_t>
std::ostream& operator<<(std::ostream& cout, const typename aoc::Grid2D<T, number_t>::node_t& node){

  cout << aoc::to_string(node);
  return cout;
}
