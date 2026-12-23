#include <iostream>
#include <string>
#include "dijkstra.hpp"

int main()
{
    std::cout << "Hello Dijkstra Algorithm!\n";

    Graph<std::string> graph;  // undirected by default
    graph.addEdge("Salvador", "Feira de Santana", 3);
    graph.addEdge("Salvador", "Camaçari", 1);
    graph.addEdge("Camaçari", "Feira de Santana", 2);

    const auto distances = graph.dijkstra("Salvador");
    graph.printDistances(distances);

    return 0;
}
