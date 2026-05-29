#include "../include/GraphMatrix.h"
#include "../include/DynamicArray.h"
#include <iostream>
#include <fstream>

void AdjacencyMatrixGraph::init(int v, bool directed) {
    vertices = v;
    isDirected = directed;
    adjMatrix = new bool*[vertices];
    weightMatrix = new int*[vertices];
    for (int i = 0; i < vertices; ++i) {
        adjMatrix[i] = new bool[vertices];
        weightMatrix[i] = new int[vertices];
        for (int j = 0; j < vertices; ++j) {
            adjMatrix[i][j] = false;
            weightMatrix[i][j] = 0;
        }
    }
}

void AdjacencyMatrixGraph::addEdge(int u, int v, int w) {
    if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
        adjMatrix[u][v] = true;
        weightMatrix[u][v] = w;
        if (!isDirected) {
            adjMatrix[v][u] = true;
            weightMatrix[v][u] = w;
        }
    }
}

void AdjacencyMatrixGraph::free() {
    for (int i = 0; i < vertices; ++i) {
        delete[] adjMatrix[i];
        delete[] weightMatrix[i];
    }
    delete[] adjMatrix;
    delete[] weightMatrix;
    adjMatrix = nullptr;
    weightMatrix = nullptr;
    vertices = 0;
}

size_t AdjacencyMatrixGraph::estimateMemory() const {
    return sizeof(*this) + (vertices * sizeof(bool*)) + (vertices * vertices * sizeof(bool))
                        + (vertices * sizeof(int*)) + (vertices * vertices * sizeof(int));
}

void generateRandomMatrixGraph(AdjacencyMatrixGraph& graph, int vertices, int edges, bool directed, int maxWeight) {
    graph.init(vertices, directed);
    int edgeCount = 0;
    int maxPossibleEdges = directed ? vertices * (vertices - 1) : (vertices * (vertices - 1)) / 2;
    if (edges > maxPossibleEdges) edges = maxPossibleEdges;

    while (edgeCount < edges) {
        int u = pseudo_rand() % vertices;
        int v = pseudo_rand() % vertices;
        if (u != v && !graph.adjMatrix[u][v]) {
            int w = (pseudo_rand() % maxWeight) + 1;
            graph.addEdge(u, v, w);
            edgeCount++;
        }
    }
}

void printMatrixGraph(const AdjacencyMatrixGraph& graph) {
    std::cout << "Adjacency Matrix (" << (graph.isDirected ? "Directed" : "Undirected") << "):\n  ";
    for (int i = 0; i < graph.vertices; ++i) std::cout << i << "\t";
    std::cout << "\n";
    for (int i = 0; i < graph.vertices; ++i) {
        std::cout << i << " ";
        for (int j = 0; j < graph.vertices; ++j) {
            if (graph.adjMatrix[i][j]) std::cout << graph.weightMatrix[i][j] << "\t";
            else std::cout << ".\t";
        }
        std::cout << "\n";
    }
}

void exportToGraphviz(const AdjacencyMatrixGraph& graph, const char* filename) {
    std::ofstream out(filename);
    if (!out) return;
    if (graph.isDirected) out << "digraph G {\n";
    else out << "graph G {\n";

    for (int i = 0; i < graph.vertices; ++i) out << "  " << i << ";\n";

    for (int i = 0; i < graph.vertices; ++i) {
        int startJ = graph.isDirected ? 0 : i;
        for (int j = startJ; j < graph.vertices; ++j) {
            if (graph.adjMatrix[i][j]) {
                if (graph.isDirected) out << "  " << i << " -> " << j << " [label=\"" << graph.weightMatrix[i][j] << "\"];\n";
                else out << "  " << i << " -- " << j << " [label=\"" << graph.weightMatrix[i][j] << "\"];\n";
            }
        }
    }
    out << "}\n";
    out.close();
}