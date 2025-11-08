#include "dijkstra.h"
#include <chrono>
#include <iostream>
#include <fstream>
#include <climits>

DijkstraResult LDG_DIJKSTRA_D_HEAP(Graph* graph, int s, int d) {
    
    DijkstraResult result;
    result.dist.resize(graph->n + 1, INT_MAX);
    result.up.resize(graph->n + 1, 0);

    DHeap heap(graph->n, d);

    for (int i = 1; i <= graph->n; i++) {
        result.up[i] = 0;
        result.dist[i] = INT_MAX;
        heap.setKey(i, INT_MAX);
    }

    heap.setKey(s, 0);
    heap.create_a_queue();

    auto start = std::chrono::high_resolution_clock::now();
    while (!heap.isEmpty()) {
        int name1, key1;
        heap.get_minimum(name1, key1);
        int i = name1;
        result.dist[i] = key1;

        Edge* p = graph->ADJ[i]; 
        while (p != nullptr) {
            int j = p->name;

            if (result.dist[j] == INT_MAX) {
                int new_distance = result.dist[i] + p->w;
                if (heap.getkey(j) > new_distance) {
                    result.up[j] = i;
                    heap.setKey(j, new_distance);
                    heap.ascent(heap.getIndex(j));
                }
            }
            p = p->next;

        }

    }
    auto end = std::chrono::high_resolution_clock::now();
    result.time = std::chrono::duration<double>(end - start).count();
    return result;
}



/*DijkstraResult LDG_DIJKSTRA_MARK(Graph* graph, int s) {
    

    DijkstraResult result;
    result.dist.resize(graph->n + 1, INT_MAX);
    result.up.resize(graph->n + 1, 0);
    std::vector<int> h(graph->n + 1, 0);                    

    for (int i = 1; i <= graph->n; i++) {
        result.up[i] = 0;
        result.dist[i] = INT_MAX;
        h[i] = 0;
    }

    result.dist[s] = 0;
    int  nq = graph->n;

    auto start = std::chrono::high_resolution_clock::now();

    while (nq > 0) {
        int i = -1;
        for (int k = 1; k <= graph->n; k++) {
            if (h[k] == 0) {
                if (i == -1 || result.dist[k] < result.dist[i]) {
                    i = k;
                }
            }
        }

        if (i == -1) break;

        h[i] = 1;
        nq--; // счетчик необработанных вершин

        Edge* p = graph->ADJ[i]; //p - сосед вершины 
        while (p != nullptr) {
            int j = p->name;
            if (h[j] == 0) {
                if (result.dist[j] > result.dist[i] + p->w) {
                    result.dist[j] = result.dist[i] + p->w;
                    result.up[j] = i;
                }
            }
            p = p->next;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    result.time = std::chrono::duration<double>(end - start).count();

    return result;
}*/

DijkstraResult LDG_DIJKSTRA_MARK(Graph* graph, int s) {
    DijkstraResult result;
    result.dist.resize(graph->n + 1, INT_MAX);
    result.up.resize(graph->n + 1, 0);
    std::vector<bool> visited(graph->n + 1, false);  

    for (int i = 1; i <= graph->n; i++) {
        result.up[i] = 0;
        result.dist[i] = INT_MAX;
        visited[i] = false;
    }

    result.dist[s] = 0;
    int remaining = graph->n;

    auto start = std::chrono::high_resolution_clock::now();

    while (remaining > 0) {
        
        int minVertex = -1;
        int minDist = INT_MAX;

        for (int i = 1; i <= graph->n; i++) {
            if (!visited[i] && result.dist[i] < minDist) {
                minDist = result.dist[i];
                minVertex = i;
            }
        }

        if (minVertex == -1) break; 

        visited[minVertex] = true;
        remaining--;

        Edge* current = graph->ADJ[minVertex];
        while (current != nullptr) {
            int neighbor = current->name;
            if (!visited[neighbor]) {
                int newDist = result.dist[minVertex] + current->w;
                if (newDist < result.dist[neighbor]) {
                    result.dist[neighbor] = newDist;
                    result.up[neighbor] = minVertex;
                }
            }
            current = current->next;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    result.time = std::chrono::duration<double>(end - start).count();

    return result;

}


void saveResultsToFile(const DijkstraResult& result, const std::string& filename, const std::string& algorithm_name, double time) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error while opening file: " << filename << std::endl;
        return;
    }

    file << "=== " << algorithm_name << " ===\n";
    file << "Working time: " << time << " seconds\n";
    file << "Shortest paths from the starting vertex: \n\n";

    for (int i = 1; i < result.dist.size(); i++) {
        file << "Vertex: " << i << ":\n";
        file << " Distance ";
        if (result.dist[i] == INT_MAX) {
            file << " infinity ";
        }
        else {
            file << result.dist[i];
        }
        file << "\n Predecessor: " << result.up[i] << "\n";

        if (result.dist[i] != INT_MAX && i != result.up[i]) {
            file << " Way: ";
            std::vector<int> path;
            int current = i;
            while (current != 0) {
                path.push_back(current);
                current = result.up[current];
            }
            std::reverse(path.begin(), path.end());
            for (size_t j = 0; j < path.size(); j++) {
                if (j > 0) file << " -> ";
                file << path[j];
            }
            file << "\n";
        }
        file << "------------------------\n";
    }
    file.close();
}

