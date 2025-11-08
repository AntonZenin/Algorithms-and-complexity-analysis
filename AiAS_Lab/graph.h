#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>

struct Edge {
    int name;  // не имя ребра, а куда оно ведет, т.е вершина - потомок
    int w;
    Edge* next; //указатель на след. ребро из той же вершины
};


struct Graph {
    int n;
    int m;
    std::vector<Edge*> ADJ; //массив указателей на списки смежности (верш.)

    Graph(int vertices);
    ~Graph();
    void addEdge(int u, int v, int weight);
    void clear();
    
    
};

//* generateRandomGraph(int n, int m, int q, int r); //random graph, q - мин. вес ребра, а r - макс.
Graph* generateRandomGraphFast(int n, int m, int q, int r);
Graph* readGraphFromFile(const std::string& filename);
#endif

