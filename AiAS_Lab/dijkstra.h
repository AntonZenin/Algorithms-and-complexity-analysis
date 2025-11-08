#ifndef DIJKSTRA_H
#define DIJKSTRA_H


#include "graph.h"
#include "d_heap.h"
#include <vector>
#include <string>

struct DijkstraResult {
    std::vector<int> dist; //массив кратчайших расстояний 
    std::vector<int> up; //массив предшественников
    double time; 
};

DijkstraResult LDG_DIJKSTRA_D_HEAP(Graph* graph, int s, int d);

DijkstraResult LDG_DIJKSTRA_MARK(Graph* graph, int s);

void saveResultsToFile(const DijkstraResult& result, const std::string& filename, const std::string& algorithm_name, double time);

#endif
