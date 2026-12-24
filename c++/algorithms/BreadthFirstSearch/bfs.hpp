#pragma once

#include <iostream>
#include <vector>
#include <queue>
#include <sstream>
#include <unordered_set>
#include <unordered_map>


template<typename T>
class Graph {
    public:
        std::unordered_map<T, std::vector<T>> adjacency_list;

        void addEdge(const T &from_vertice, const T &to_vertice) {
            adjacency_list[from_vertice].push_back(to_vertice);
        }

        std::vector<T> breadthFirstSearch(const T &initial_vertice) {
            std::unordered_set<T> visited;
            std::queue<T> queue;
            std::vector<T> path;

            visited.insert(initial_vertice);
            queue.push(initial_vertice);

            while(queue.size() != 0) {
                T vertice = queue.front();
                queue.pop();
                std::cout << "De-queueing " << vertice << std::endl;
                path.push_back(vertice);

                for (auto const& item : adjacency_list[vertice]) {
                    T adjacent_vertice = item;
                    if(!visited.count(adjacent_vertice)) {
                        visited.insert(adjacent_vertice);
                        std::cout << "Queueing " << adjacent_vertice << std::endl;
                        queue.push(adjacent_vertice);
                    }
                }
            }
            return path;    
        }

        void printPath(std::vector<T> &path, std::ostream &out = std::cout) const {
            std::ostringstream oss;
            for(auto const &item : path) {
                oss << item << " ";
            }
            out << "Traveled path: " << oss.str() << std::endl;
        }
};