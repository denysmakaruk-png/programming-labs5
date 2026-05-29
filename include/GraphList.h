#ifndef GRAPH_LIST_H
#define GRAPH_LIST_H

#include "GraphMatrix.h"
#include <cstddef>

struct AdjListNode {
    int target;
    int weight;
    AdjListNode* next;
};

struct AdjacencyListGraph {
    int vertices;
    bool isDirected;
    AdjListNode** headArray;

    void init(int v, bool directed);
    void addEdgeDirect(int u, int v, int w);
    void addEdge(int u, int v, int w);
    void free();
    size_t estimateMemory() const;
};

void convertMatrixToList(const AdjacencyMatrixGraph& src, AdjacencyListGraph& dest);
void convertListToMatrix(const AdjacencyListGraph& src, AdjacencyMatrixGraph& dest);
void printListGraph(const AdjacencyListGraph& graph);

#endif