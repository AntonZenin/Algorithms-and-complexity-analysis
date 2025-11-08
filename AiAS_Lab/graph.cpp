#include "graph.h"
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <fstream>




Graph::Graph(int vertices) : n(vertices), m(0) {
    if (n <= 0) {
        throw std::invalid_argument("Number of vertices must be positive");
    }

    ADJ.resize(n + 1, nullptr);
}

Graph::~Graph() {
    clear();
}

void Graph::clear() {
    for (int i = 1; i <= n; i++) {
        Edge* current = ADJ[i];
        while (current != nullptr) {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }
        ADJ[i] = nullptr;
    }
    m = 0;
}

void Graph::addEdge(int u, int v, int weight) {
    if (u < 1 || u > n || v < 1 || v > n) {
        throw std::out_of_range("Vertex index out of bounds");
    }
    if (weight < 0) {
        throw std::invalid_argument("Weight must be non-negative");
    }

    Edge* newEdge = new Edge;
    newEdge->name = v;
    newEdge->w = weight;
    newEdge->next = ADJ[u];
    ADJ[u] = newEdge; //установка нового ребра в начало списка

    m++;
}


Graph* readGraphFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open input file");
    }

    int n, m, s, d;
    file >> n >> m >> s >> d;

    Graph* graph = new Graph(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        file >> u >> v >> w;
        graph->addEdge(u, v, w);
    }
    file.close();
    std::cout << "We have read graph with: " << n << " vertices, " << m << " edges" << std::endl;
    return graph;
}

/*Graph* generateRandomGraph(int n, int m, int q, int r) {
    if (n <= 0 || m < 0) {
        throw std::invalid_argument("Invalid graph parameters");
    }
    if (q > r) {
        throw std::invalid_argument("q must be less than or equal to r");
    }

    Graph* graph = new Graph(n);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> weight_dist(q, r);
    std::uniform_int_distribution<> vertex_dist(1, n);

    int edges_added = 0;
    int max_attempts = m * 10;
    int attempts = 0;

    while (edges_added < m && attempts < max_attempts) {
        int u = vertex_dist(gen);  //начальная и конечная вершины от 1 до n
        int v = vertex_dist(gen);

        if (u != v) {
            bool edge_exists = false;
            Edge* current = graph->ADJ[u]; //чтобы ребро не повторялось
            while (current != nullptr) {
                if (current->name == v) {
                    edge_exists = true;
                    break;
                }
                current = current->next;
            }
            if (!edge_exists) {
                int weight = weight_dist(gen);
                graph->addEdge(u, v, weight);
                edges_added++;
            }
        }
        attempts++;
    }
    if (edges_added < m) {
        std::cout << "Warning: Only " << edges_added << " from " << m << " edges" << std::endl;
    }
    return graph;
}*/

Graph* generateRandomGraphFast(int n, int m, int q, int r) {
    Graph* graph = new Graph(n);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> weight_dist(q, r);
    std::uniform_int_distribution<> vertex_dist(1, n);

    for (int i = 0; i < m; i++) {
        int u = vertex_dist(gen);
        int v = vertex_dist(gen);
        if (u != v) {
            int weight = weight_dist(gen);
            graph->addEdge(u, v, weight);
        }
    }
    return graph;
}