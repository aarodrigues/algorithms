#pragma once

#include <iostream>
#include <stack>
#include <sstream>
#include <unordered_set>
#include <unordered_map>
#include <vector>

template<typename T>
class Graph {
    public:
        std::unordered_map<T, std::vector<T>> adjacency_list;

        void addEdge(const T &from_vertice, const T &to_vertice) {
            adjacency_list[from_vertice].push_back(to_vertice);
        }

        std::vector<T> deepFirtSearch(const T &initial_vertice) {
            std::unordered_set<T> visited;
            std::stack<T> stack;
            std::vector<T> path;
            
            stack.push(initial_vertice);

            while(stack.size() != 0) {
                T vertice = stack.top();
                stack.pop();
                if(visited.count(vertice)) continue;
                visited.insert(vertice);
                std::cout << "De-stacking " << vertice << std::endl;
                path.push_back(vertice);

                for (auto const& item : adjacency_list[vertice]) {
                    if(!visited.count(item)) {
                        std::cout << "Stacking " << item << std::endl;
                        stack.push(item);
                    }
                }
            }
            return path;
        }

        void printPath(const std::vector<T> &path, std::ostream &out = std::cout) const {
            std::ostringstream oss;
            for(auto const &item : path) {
                oss << item << " ";
            }
            out << "Traveled path: " << oss.str() << std::endl;
        }
};