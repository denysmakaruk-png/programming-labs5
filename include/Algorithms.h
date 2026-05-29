#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "GraphMatrix.h"
#include "GraphList.h"

int findComponentsMatrix(const AdjacencyMatrixGraph& graph, bool verbose = true);
int findComponentsList(const AdjacencyListGraph& graph, bool verbose = true);

void runBFSMatrix(const AdjacencyMatrixGraph& graph, int startNode, bool sortByWeight);
void runBFSList(const AdjacencyListGraph& graph, int startNode, bool sortByWeight);

void runDijkstraMatrix(const AdjacencyMatrixGraph& graph, int src, int target = -1);
void runDijkstraList(const AdjacencyListGraph& graph, int src, int target = -1);

void runKahnMatrix(const AdjacencyMatrixGraph& graph);
void runKahnList(const AdjacencyListGraph& graph);

void runSpanningTreeMatrix(const AdjacencyMatrixGraph& graph, int startNode);
void runSpanningTreeList(const AdjacencyListGraph& graph, int startNode);

void runPrimMSTMatrix(const AdjacencyMatrixGraph& graph);
void runPrimMSTList(const AdjacencyListGraph& graph);

#endif