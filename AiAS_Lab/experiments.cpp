#include "experiments.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <cmath>
#include "graph.h"
#include "dijkstra.h"


using namespace std;


void runExperiment_3_1() {
    ofstream file("experiment_3_1.csv");
    

    file << "n,m,time_heap,time_mark,graph_type" << endl;
    

    for (int n = 101; n <= 10001; n += 100) {                                //נאחנוזוםםûו דנאפû
        int m = (n * n) / 10;
        m = min(m, n * (n - 1));

        //Graph* graph = generateRandomGraph(n, m, 1, 1000000); 
        Graph* graph = generateRandomGraphFast(n, m, 1, 1000000);

        auto start = chrono::high_resolution_clock::now();
        auto result = LDG_DIJKSTRA_D_HEAP(graph, 1, 3);
        auto end = chrono::high_resolution_clock::now();
        double time_heap = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        result = LDG_DIJKSTRA_MARK(graph, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark = chrono::duration<double>(end - start).count();

        file << n << "," << m << "," << time_heap << "," << time_mark << ",sparse" << endl;

        delete graph;
        cout << "3.1.a: n=" << n << " completed" << endl; 
    }

    for (int n = 101; n <= 5001; n += 100) {                            //ןכמעםûו דנאפû
        int m = n * n;
        m = min(m, n * (n - 1));

        //Graph* graph = generateRandomGraph(n, m, 1, 1000000);
        Graph* graph = generateRandomGraphFast(n, m, 1, 1000000);

        auto start = chrono::high_resolution_clock::now();
        auto result = LDG_DIJKSTRA_D_HEAP(graph, 1, 3);
        auto end = chrono::high_resolution_clock::now();
        double time_heap = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        result = LDG_DIJKSTRA_MARK(graph, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark = chrono::duration<double>(end - start).count();

        file << n << "," << m << "," << time_heap << "," << time_mark << ",dense" << endl;

        delete graph;
        cout << "3.1.b: n=" << n << " completed" << endl;
    }
    file.close();
    
    cout << "Experiment 3.1 completed" << endl;
}

void runExperiment_3_2() {
    ofstream file("experiment_3_2.csv");
    

    file << "n,m,time_heap,time_mark,graph_type" << endl;
    

    for (int n = 101; n <= 10001; n += 100) {
        int m = 100 * n;
        m = min(m, n * (n - 1));

        Graph* graph = generateRandomGraphFast(n, m, 1, 1000000);

        auto start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_D_HEAP(graph, 1, 3);
        auto end = chrono::high_resolution_clock::now();
        double time_heap = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_MARK(graph, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark = chrono::duration<double>(end - start).count();

        file << n << "," << m << "," << time_heap << "," << time_mark << ",100n" << endl;

        delete graph;
        cout << "3.2.a: n=" << n << " completed" << endl;
    }

    for (int n = 101; n <= 5001; n += 100) {
        int m = 1000 * n;
        m = min(m, n * (n - 1));

        Graph* graph = generateRandomGraphFast(n, m, 1, 1000000);

        auto start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_D_HEAP(graph, 1, 3);
        auto end = chrono::high_resolution_clock::now();
        double time_heap = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_MARK(graph, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark = chrono::duration<double>(end - start).count();

        file << n << "," << m << "," << time_heap << "," << time_mark << ",1000n" << endl;

        delete graph;
        cout << "3.2.b: n=" << n << " completed" << endl;
    }
    file.close();
    
    cout << "Experiment 3.2 completed" << endl;
}

void runExperiment_3_3() {
    ofstream file("experiment_3_3.csv");
    file << "m,time_heap,time_mark" << endl;
    const int n = 10001;

    for (int m = 100000; m <= 5000000; m += 100000) {
        int actual_m = min(m, n * (n - 1));
        

        Graph* graph = generateRandomGraphFast(n, actual_m, 1, 1000000);

        auto start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_D_HEAP(graph, 1, 3);
        auto end = chrono::high_resolution_clock::now();
        double time_heap = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_MARK(graph, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark = chrono::duration<double>(end - start).count();

        file << actual_m << "," << time_heap << "," << time_mark << endl;

        delete graph;
        cout << "3.3: m=" << actual_m << " completed" << endl;

        if (actual_m == n * (n - 1)) {
            cout << "The maximum m for n has been reached=" << n << endl;
            break;
        }
    }
    file.close();
    cout << "Experiment 3.3 completed" << endl;

    
}

void runExperiment_3_4() {
    ofstream file_a("experiment_3_4_a.csv");
    ofstream file_b("experiment_3_4_b.csv");

    file_a << "r,time_heap,time_mark" << endl;
    file_b << "r,time_heap,time_mark" << endl;

    const int n = 1001;
    int m_a = min(n * n, n * (n - 1));
    int m_b = 1000 * n;

    for (int r = 1; r <= 200; r++) {
        
        Graph* graph_a = generateRandomGraphFast(n, m_a, 1, r);

        auto start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_D_HEAP(graph_a, 1, 3);
        auto end = chrono::high_resolution_clock::now();
        double time_heap_a = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_MARK(graph_a, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark_a = chrono::duration<double>(end - start).count();

        file_a << r << "," << time_heap_a << "," << time_mark_a << endl;

        delete graph_a;
        cout << "3.4: r=" << r << " completed" << endl;

        
        Graph* graph_b = generateRandomGraphFast(n, m_b, 1, r);

        start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_D_HEAP(graph_b, 1, 3);
        end = chrono::high_resolution_clock::now();
        double time_heap_b = chrono::duration<double>(end - start).count();

        start = chrono::high_resolution_clock::now();
        LDG_DIJKSTRA_MARK(graph_b, 1);
        end = chrono::high_resolution_clock::now();
        double time_mark_b = chrono::duration<double>(end - start).count();

        file_b << r << "," << time_heap_b << "," << time_mark_b << endl;

        delete graph_b;

        cout << "3.4: r=" << r << " completed" << endl;
    }

    file_a.close();
    file_b.close();
    cout << "Experiment 3.4 completed" << endl;
}