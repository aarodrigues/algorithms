#pragma once

#include <cstdlib>
#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <functional>
#include <limits>
#include <concepts>
#include <type_traits>

enum class Direction {
    Undirected,
    Directed
};

// T is the vertex type, Weight the type of edge costs and heuristic estimates.
template<typename T, typename Weight = int>
    requires std::integral<Weight> || std::floating_point<Weight>
class Graph {
     public:
        using WeightType = Weight;
        static constexpr WeightType inf = std::numeric_limits<WeightType>::has_infinity
                                              ? std::numeric_limits<WeightType>::infinity()
                                              : std::numeric_limits<WeightType>::max();
        
        struct Edge {
            T to;
            WeightType weight;
        };

        explicit Graph(Direction direction = Direction::Undirected) : direction_(direction) {}

        void addEdge(const T &from, const T &to, const WeightType &weight) {
            adjacency_[from].push_back({to, weight});
            if(direction_ == Direction::Undirected) {
                adjacency_[to].push_back({from, weight});
            }else {
                adjacency_.try_emplace(to);   // creates an empty edge list for a sink vertex
            }
        }

        // The heuristic function must return a WeightType value.
        template <typename Heuristic>
            requires std::regular_invocable<Heuristic, const T &, const T &>
            && std::same_as<std::invoke_result_t<Heuristic, const T &, const T &>, WeightType>
        std::map<T, WeightType> aStar(const T &start, const T &goal, Heuristic heuristic) const{
            std::map<T,WeightType> vertex_distances;

            for(const auto &[vertex, edges] : adjacency_) {
                vertex_distances[vertex] = inf;
            }

            using Entry = std::pair<WeightType, T>;
            std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> min_distance;
            vertex_distances[start] = 0;

            // Priority is f(n) = g(n) + h(n) where f(n) is the total cost of the node (estimated_distance), 
            // g(n) is the cost from the start node to the current node, and h(n) is the heuristic estimated cost from the current node to the goal node.
            min_distance.emplace(heuristic(start, goal), start);

            while(!min_distance.empty()){
                auto [estimated_distance, vertex] = min_distance.top();
                min_distance.pop();

                if(vertex == goal) {
                    break;
                }

                if(estimated_distance > vertex_distances[vertex] + heuristic(vertex, goal)) continue;  // outdated entry

                auto it = adjacency_.find(vertex);
                if (it == adjacency_.end()) continue;

                for(const auto &[to, weight] : it->second) {
                    const WeightType candidate = vertex_distances[vertex] + weight;
                    if (candidate < vertex_distances[to]) {
                        vertex_distances[to] = candidate;
                        min_distance.emplace(candidate + heuristic(to, goal), to);
                    }
                }
            }

            return vertex_distances;
        }

        void printAdjacencies(std::ostream &out = std::cout) const {
            for (const auto &[vertex, edges] : adjacency_) {
                out << "vertex: ";
                printVertex(out, vertex);
                out << "->";
                for (const auto &[to, weight] : edges) {
                    out << '(';
                    printVertex(out, to);
                    out << ',' << weight << ')';
                }
                out << '\n';
            }
        }

        static void printDistances(const std::map<T,WeightType> &vertex_distances, std::ostream &out = std::cout) {
            for(const auto &[vertex, distance] : vertex_distances) {
                out << '(';
                printVertex(out, vertex);
                out << ',' << distance << ')' << '\n';
            }
        }

        private:
            Direction direction_;
            std::map<T,std::vector<Edge>> adjacency_;

            // Pairs (board coordinates) have no operator<<, so print them as (x,y).
            static void printVertex(std::ostream &out, const T &vertex) {
                if constexpr (requires { vertex.first; vertex.second; }) {
                    out << '(' << vertex.first << ',' << vertex.second << ')';
                } else {
                    out << vertex;
                }
            }
};