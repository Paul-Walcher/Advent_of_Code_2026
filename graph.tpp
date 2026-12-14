
#include "aoc_std.h"

namespace aoc{

  template<class T, class number_t>
  Graph<T, number_t>::Node::Node(){}

  template<class T, class number_t>
  Graph<T, number_t>::Node::Node(const T& given_id){
    id = given_id;
  }

  template<class T, class number_t>
  template<edge_list_initializer_t<T, number_t> iterator_t>
  Graph<T, number_t>::Node::Node(const T& given_id, iterator_t begin, iterator_t end){

    id = given_id;

    while (begin != end){

      const std::pair<std::shared_ptr<typename Graph<T, number_t>::Node>, number_t>& connection = (*begin);

      edges[connection->first] = connection->second;

      begin++;
    }

  }//Node::Node

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::connected(const std::shared_ptr<typename Graph<T, number_t>::Node>& nptr) const{
    return edges.contains(nptr);
  }//connected

  template<class T, class number_t>
  number_t Graph<T, number_t>::Node::distance(const std::shared_ptr<typename Graph<T, number_t>::Node>& nptr) const{

    if (connected(nptr)) return edges[nptr];
    else return std::numeric_limits<number_t>::max();
  }

  template<class T, class number_t>
  const T& Graph<T, number_t>::Node::get_id() const{
    return id;
  }

  template<class T, class number_t>
  template<class I, edge_list_receiver_t<I, T, number_t> iterator_t>
  void Graph<T, number_t>::Node::get_edges(iterator_t begin, iterator_t end) const{

    auto edge_begin = edges.being();
    auto edge_end = edges.end();

    while (edge_begin != edge_end && begin != end){

      (*begin) = (*edge_begin);

      edge_begin++;
      begin++;
    }

  }//get edges

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::add_directed_edge(const std::shared_ptr<typename Graph<T, number_t>::Node>& nptr, number_t dist){

    bool edge_overwritten = edges.contains(nptr);

    edges[nptr] = dist;

    return edge_overwritten;
  }//add_directed_edge

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::add_undirected_edge(const std::shared_ptr<typename Graph<T, number_t>::Node>& nptr, number_t dist){

    bool this_overwritten = add_directed_edge(nptr, dist);
    bool other_overwritten = nptr->add_directed_edge(get_shared_ptr(), dist);

    return (this_overwritten || other_overwritten);
  }//add_undirected_edge

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::remove_directed_edge(const std::shared_ptr<typename Graph<T, number_t>::Node>& nptr){

    if (!connected(nptr)) return false;

    edges.erase(edges.find(edges.begin(), edges.end(), nptr));
    return true;

  }//remove directed edge

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::remove_undirected_edge(const std::shared_ptr<typename Graph<T, number_t>::Node>& nptr){

    bool this_successful = remove_directed_edge(nptr);
    bool other_successful = nptr->remove_directed_edge(get_shared_ptr());


    return (this_successful || other_successful);

  }//remove undirected edge

  //shared ptr
  template<class T, class number_t>
  std::shared_ptr<typename Graph<T, number_t>::Node> Graph<T, number_t>::Node::get_shared_ptr(){
    return this->shared_from_this();
  }

  template<class T, class number_t>
  std::shared_ptr<const typename Graph<T, number_t>::Node> Graph<T, number_t>::Node::get_shared_ptr() const {
    return this->shared_from_this();
  }

}//namespace aoc


namespace std{

  template<class T, class number_t>
  std::string to_string(const typename aoc::Graph<T, number_t>::Node& node){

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
  std::string to_string(const aoc::Graph<T, number_t>& graph){

    std::stringstream gstream;

    for (const auto& p : graph.nodes){

      gstream << std::to_string(*p.second) << "\n\n";

    }

    return gstream.str();
  }

}
