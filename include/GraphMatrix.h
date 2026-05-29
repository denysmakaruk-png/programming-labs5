#ifndef GRAPH_MATRIX_H
#define GRAPH_MATRIX_H

#include <cstddef>

struct AdjacencyMatrixGraph {
    int vertices;
    bool isDirected;
    bool** adjMatrix;
    int** weightMatrix;

    void init(int v, bool directed);
    void addEdge(int u, int v, int w);
    void free();
    size_t estimateMemory() const;
};

void generateRandomMatrixGraph(AdjacencyMatrixGraph& graph, int vertices, int edges, bool directed, int maxWeight = 20);
void printMatrixGraph(const AdjacencyMatrixGraph& graph);
void exportToGraphviz(const AdjacencyMatrixGraph& graph, const char* filename);

#endif