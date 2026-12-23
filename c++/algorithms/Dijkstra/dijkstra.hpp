#pragma once

#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <functional>
#include <limits>


enum class Direction {
    Undirected,
    Directed
};

template<typename T>
class Graph {
     public:
        using WeightType = int;
        static constexpr WeightType inf = std::numeric_limits<WeightType>::max();

        struct Edge {
            T to;
            WeightType weight;
        };
        
        explicit Graph(Direction direction = Direction::Undirected) : diretional_(direction) {}

        
        void addEdge(const T &from, const T &to, const int &weight) {
            adjacency_[from].push_back({to, weight});
            if(diretional_ == Direction::Undirected) {
                adjacency_[to].push_back({from, weight});
            }else {
                adjacency_.try_emplace(to);   // creates an empty edge list for a sink vertex
            }
        }

        std::map<T, WeightType> dijkstra(const T &start) const { 
            std::map<T,WeightType> vertex_distances;

            for(const auto &[vertex, edges] : adjacency_) {
                vertex_distances[vertex] = inf;
            }

            using Entry = std::pair<WeightType, T>;
            std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> min_distance;
            vertex_distances[start] = 0;
            min_distance.emplace(0,start);

            while(!min_distance.empty()) {

                const auto [v_distance, vertex] = min_distance.top();
                min_distance.pop();

                auto it = adjacency_.find(vertex);

                if (v_distance > vertex_distances[vertex]) continue;  // outdated entry
                if (it == adjacency_.end()) continue;

                for (const auto &[to, weight] : it->second) {
                const WeightType candidate = vertex_distances[vertex] + weight;
                    if (candidate < vertex_distances[to]) {
                        vertex_distances[to] = candidate;
                        min_distance.emplace(candidate, to);
                    }
                }
            }
            return vertex_distances;
        }

        void printAdjacencies(std::ostream &out = std::cout) const {
            for (const auto &[vertex, edges] : adjacency_) {
                out << "vertex: " << vertex << "->";
                for (const auto &[to, weight] : edges) {
                    out << '(' << to << ',' << weight << ')';
                }
                out << '\n';
            }
        }

        static void printDistances(const std::map<T,WeightType> &vertex_distances, std::ostream &out = std::cout) {
            for(const auto &[vertex, distance] : vertex_distances) {
                out << vertex << " is located at distance of " << distance << '\n';
            }
        }

    private:
        Direction diretional_;
        std::map<T,std::vector<Edge>> adjacency_;
};