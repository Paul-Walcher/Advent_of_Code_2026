
#include "aoc_std.h"

namespace aoc{

  template<class T, class number_t>
  Graph<T, number_t>::Node::Node(){}

  template<class T, class number_t>
  Graph<T, number_t>::Node::Node(T value){
    content = value;
  }

  template<class T, class number_t>
  template<class iterator_t>
  Graph<T, number_t>::Node::Node(T value, iterator_t begin, iterator_t end){

    content = value;

    while (begin != end){

      std::tuple<typename Graph<T, number_t>::Node, number_t>& edge = (*begin);
      add_directed_edge(std::get<0>(edge), std::get<1>(edge));

      begin++;
    }

  }

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::connected(const Node& other_node) const{

    typename std::unordered_map<std::shared_ptr<Node>, number_t>::iterator it;

    it = std::find_if(
                        edges.begin(),
                        edges.end(),
                        [&](const std::pair<std::shared_ptr<Node>, number_t>& edge){

                          return (edge.first.get() == &other_node);
                        }
                        );

    return (it != edges.end());
  }

  template<class T, class number_t>
  number_t Graph<T, number_t>::Node::distance(const Node& other_node) const {

    typename std::unordered_map<std::shared_ptr<Node>, number_t>::iterator it;

    it = std::find_if(
                        edges.begin(),
                        edges.end(),
                        [&](const std::pair<std::shared_ptr<Node>, number_t>& edge){

                          return (edge.first.get() == &other_node);
                        }
                        );

    if (it == edges.end()) throw std::runtime_error("No such connection exists");

    return (it->second);
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::add_directed_edge(Node& other_node, number_t dist){

    typename std::unordered_map<std::shared_ptr<Node>, number_t>::iterator it;

    it = std::find_if(
                        edges.begin(),
                        edges.end(),
                        [&](const std::pair<std::shared_ptr<Node>, number_t>& edge){

                          return (edge.first.get() == &other_node);
                        }
                        );

    bool previous_edge_removed = (it != edges.end());

    std::shared_ptr<Node> ptr(&other_node);
    edges[ptr] = dist;

    return previous_edge_removed;
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::add_undirected_edge(Node& other_node, number_t dist){

    bool removed_this = add_directed_edge(other_node, dist);
    bool removed_other = other_node.add_directed_edge((*this), dist);

    return (removed_this || removed_other);
  }

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::remove_directed_edge(Node& other_node){

      typename std::unordered_map<std::shared_ptr<Node>, number_t>::iterator it;

      it = std::remove_if(
                          edges.begin(),
                          edges.end(),
                          [&](const std::pair<std::shared_ptr<Node>, number_t>& edge){

                            return (edge.first.get() == &other_node);
                          }
                          );

      return (it != edges.end());

  }

  template<class T, class number_t>
  bool Graph<T, number_t>::Node::remove_undirected_edge(Node& other_node){

    bool removed_this = remove_directed_edge(other_node);
    bool removed_other = other_node.remove_directed_edge((*this));

    return (removed_this && removed_other);
  }

}
