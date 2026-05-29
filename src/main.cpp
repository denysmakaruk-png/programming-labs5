#include "../include/GraphMatrix.h"
#include "../include/GraphList.h"
#include "../include/Algorithms.h"
#include <iostream>
#include <chrono>

void runDemoMode() {
    std::cout << "\n=========================================\n"
              << "         RUNNING DEMONSTRATION MODE      \n"
              << "=========================================\n";
    AdjacencyMatrixGraph mGraph; mGraph.init(6, false);
    mGraph.addEdge(0, 1, 4); mGraph.addEdge(0, 2, 3);
    mGraph.addEdge(1, 2, 1); mGraph.addEdge(1, 3, 2);
    mGraph.addEdge(2, 3, 4); mGraph.addEdge(3, 4, 2);
    mGraph.addEdge(4, 5, 6);

    std::cout << "\n[Initial State]\n"; printMatrixGraph(mGraph);
    exportToGraphviz(mGraph, "demo_graph.dot");

    std::cout << "\n[Transforming into List Representation]\n";
    AdjacencyListGraph lGraph; convertMatrixToList(mGraph, lGraph); printListGraph(lGraph);

    std::cout << "\n[Executions]\n";
    findComponentsMatrix(mGraph, true);
    runBFSMatrix(mGraph, 0, false);
    runBFSMatrix(mGraph, 0, true);
    runDijkstraMatrix(mGraph, 0, 4);

    mGraph.free(); lGraph.free();
}

void runBenchmarkMode() {
    std::cout << "\n=========================================\n"
              << "          RUNNING BENCHMARK MODE         \n"
              << "=========================================\n";
    const int v = 200, e = 1500;
    AdjacencyMatrixGraph mGraph; generateRandomMatrixGraph(mGraph, v, e, false);
    AdjacencyListGraph lGraph; convertMatrixToList(mGraph, lGraph);

    std::cout << "Memory Allocation Profile:\n"
              << "  Matrix Representation: ~" << mGraph.estimateMemory() << " bytes\n"
              << "  List Representation:   ~" << lGraph.estimateMemory() << " bytes\n\n";

    std::cout.setstate(std::ios_base::failbit);
    auto start = std::chrono::high_resolution_clock::now();
    findComponentsMatrix(mGraph, false);
    auto end = std::chrono::high_resolution_clock::now();
    long long tMat = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    start = std::chrono::high_resolution_clock::now();
    findComponentsList(lGraph, false);
    end = std::chrono::high_resolution_clock::now();
    long long tLst = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    std::cout.clear();

    std::cout << "Execution Timings:\n"
              << "  Component Search (Matrix): " << tMat << " us\n"
              << "  Component Search (List):   " << tLst << " us\n";

    mGraph.free(); lGraph.free();
}

void runInteractiveMode() {
    std::cout << "\n=========================================\n"
              << "       INTERACTIVE DIALOGUE MODE         \n"
              << "=========================================\n";
    int v, e; bool d;
    std::cout << "Vertices: "; std::cin >> v;
    std::cout << "Edges: "; std::cin >> e;
    std::cout << "Is Directed? (1=Yes, 0=No): "; std::cin >> d;

    AdjacencyMatrixGraph mGraph; generateRandomMatrixGraph(mGraph, v, e, d);
    AdjacencyListGraph lGraph; convertMatrixToList(mGraph, lGraph);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n1. Print\n2. Connectivity\n3. BFS\n4. Dijkstra\n5. Kahn TopSort\n6. Spanning Tree\n7. Prim MST\n8. Graphviz Export\n0. Exit\nChoice: ";
        std::cin >> choice;
        if (choice == 1) { printMatrixGraph(mGraph); printListGraph(lGraph); }
        else if (choice == 2) findComponentsMatrix(mGraph, true);
        else if (choice == 3) runBFSMatrix(mGraph, 0, true);
        else if (choice == 4) runDijkstraMatrix(mGraph, 0, -1);
        else if (choice == 5) runKahnMatrix(mGraph);
        else if (choice == 6) runSpanningTreeMatrix(mGraph, 0);
        else if (choice == 7) runPrimMSTMatrix(mGraph);
        else if (choice == 8) exportToGraphviz(mGraph, "interactive_graph.dot");
    }
    mGraph.free(); lGraph.free();
}

int main() {
    int mode = -1;
    while (mode != 0) {
        std::cout << "\n--- MAIN MENU ---\n1. Demo\n2. Benchmark\n3. Interactive\n0. Shutdown\nMode: ";
        std::cin >> mode;
        if (mode == 1) runDemoMode();
        else if (mode == 2) runBenchmarkMode();
        else if (mode == 3) runInteractiveMode();
    }
    return 0;
}