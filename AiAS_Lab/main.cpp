#include <iostream>
#include <fstream>
#include <string>
#include "graph.h"
#include "d_heap.h"
#include "dijkstra.h"
using namespace std;


enum Mode {MANUAL, EXPERIMENT };

void runExperiment_3_1();
void runExperiment_3_2();
void runExperiment_3_3();
void runExperiment_3_4();


int main(int argc, char* argv[]) {

    cout << "Input MODE (1 - MANUAL, 2 - EXPERIMENTS): ";
    int choice;
    cin >> choice;
    Mode mode = (choice == 1) ? MANUAL : EXPERIMENT;


    if (mode == MANUAL) {
        try {
            cout << "=== MANUAL INPUT MODE ===" << endl;
            Graph* graph = readGraphFromFile("input.txt");
            std::ifstream params("input.txt");

            int n, m, s, d;
            params >> n >> m >> s >> d;
            params.close();

            DijkstraResult result_heap = LDG_DIJKSTRA_D_HEAP(graph, s, d);
            DijkstraResult result_mark = LDG_DIJKSTRA_MARK(graph, s);

            saveResultsToFile(result_heap, "output_heap.txt", "Dijkstra algorithm with " + std::to_string(d) + "-heap", result_heap.time);
            saveResultsToFile(result_mark, "output_mark.txt", "Dijkstra algorithm with labels", result_mark.time);

            std::cout << "=== ALGORITHMS COMPARISON ===\n";
            std::cout << "Graph: " << n << " vertices, " << m << " edges\n";
            std::cout << "D-heap (" << d << "-heap): " << result_heap.time << " seconds\n";
            std::cout << "Labels: " << result_mark.time << " seconds\n";

            bool results_match = true;
            for (int i = 1; i <= n; i++) {
                if (result_heap.dist[i] != result_mark.dist[i]) {
                    results_match = false;
                    break;
                }
            }
            std::cout << "Results are equal: " << (results_match ? "YES" : "NO") << "\n";

            delete graph;
        }
        catch (const std::exception& error) {
            std::cerr << "Error: " << error.what() << std::endl;
            return 1;



        }
    
    }
    else {

        cout << "===EXPERIMENTS MODE===" << endl;
        
        runExperiment_3_1();
        runExperiment_3_2();
        runExperiment_3_3();
        runExperiment_3_4();

        cout << "All experiments completed!" << endl;
        cout << "Results were saved in CSV files:" << endl;
        cout << "- experiment_3_1.csv" << endl;
        
        cout << "- experiment_3_2_.csv" << endl;
        
        cout << "- experiment_3_3.csv" << endl;
        cout << "- experiment_3_4_a.csv" << endl;
        cout << "- experiment_3_4_b.csv" << endl;

    }
    

    return 0;
}