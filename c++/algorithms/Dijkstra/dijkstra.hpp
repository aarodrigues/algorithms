#include <iostream>
#include <map>
#include <vector>
#include <set>
#include <limits>

// #define INFINIT INT16_MAX

template<typename T>
class Graph {
     public:
        int num_vertices;
        bool bidiretional;
        const int INF = std::numeric_limits<int>::max();
        // map content: from_node -> pair(to_node, weight)  
        std::map<T,std::vector<std::pair<T,int>>> adjacency_map;
        
        Graph(const int &num_vertices, bool bidiretional=true) : num_vertices(num_vertices), bidiretional(bidiretional) {}

        void addEdge(const T &from_vertice, const T &&to_vertice, const int &weight) {
            adjacency_map[from_vertice].push_back(std::make_pair(to_vertice,weight));
            if(this->bidiretional) {
                adjacency_map[to_vertice].push_back(std::make_pair(from_vertice,weight));
            }else {
                adjacency_map[to_vertice];   // creates an empty edge list for a sink vertex
            }
        }

        void printAdjacencies() {
            for(auto v_list : adjacency_map) {
                std::cout << "vertice: " << v_list.first << "->";
                for(auto adj_vertice : v_list.second) {
                    std::cout << "(" << adj_vertice.first << "," << adj_vertice.second << ")";
                }
                std::cout << std::endl;
            }
        }

        void dijkstra(const T &start_vertice) {
            std::map<T,int> vertice_distances;

            for(auto adj_vertice : adjacency_map) {
                vertice_distances[adj_vertice.first] = std::numeric_limits<int>::max();

            }

            std::set<std::pair<int,T>> min_distance;
            vertice_distances[start_vertice] = 0;
            min_distance.insert(std::make_pair(0,start_vertice));

            while(!min_distance.empty()) {
                auto pair = *(min_distance.begin());
                T vertice = pair.second;
                int v_distance = pair.first; 
                min_distance.erase(min_distance.begin());

                for(auto child_pair : adjacency_map[vertice]) {
                    if(v_distance + child_pair.second < vertice_distances[child_pair.first]) {
                        // I set is not possible to update an unique value from pair is not possible 
                        // So it is necessary to remove the old pair and insert a new one
                        T destination_vertice = child_pair.first;
                        auto v_item = min_distance.find(std::make_pair(vertice_distances[destination_vertice], destination_vertice));
                        if(v_item != min_distance.end()) {
                            min_distance.erase(v_item);
                        }
                        // Insert new pair to update distance
                        vertice_distances[destination_vertice] = v_distance + child_pair.second;
                        min_distance.insert(std::make_pair(vertice_distances[destination_vertice], destination_vertice));
                    }
                }
            }
            this->printDistances(vertice_distances);
        }

        void printDistances(std::map<T,int> vertice_distances) {
            for(auto vertice_distance : vertice_distances) {
                std::cout << vertice_distance.first << " is located at distance of " << vertice_distance.second << std::endl;
            }
        }
};