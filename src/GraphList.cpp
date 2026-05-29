#include "../include/GraphList.h"
#include <iostream>

void AdjacencyListGraph::init(int v, bool directed) {
    vertices = v;
    isDirected = directed;
    headArray = new AdjListNode*[vertices];
    for (int i = 0; i < vertices; ++i) headArray[i] = nullptr;
}

void AdjacencyListGraph::addEdgeDirect(int u, int v, int w) {
    AdjListNode* newNode = new AdjListNode{v, w, headArray[u]};
    headArray[u] = newNode;
}

void AdjacencyListGraph::addEdge(int u, int v, int w) {
    if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
        addEdgeDirect(u, v, w);
        if (!isDirected) {
            addEdgeDirect(v, u, w);
        }
    }
}

void AdjacencyListGraph::free() {
    for (int i = 0; i < vertices; ++i) {
        AdjListNode* curr = headArray[i];
        while (curr != nullptr) {
            AdjListNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
    delete[] headArray;
    headArray = nullptr;
    vertices = 0;
}

size_t AdjacencyListGraph::estimateMemory() const {
    size_t total = sizeof(*this) + (vertices * sizeof(AdjListNode*));
    for (int i = 0; i < vertices; ++i) {
        AdjListNode* curr = headArray[i];
        while (curr != nullptr) {
            total += sizeof(AdjListNode);
            curr = curr->next;
        }
    }
    return total;
}

void convertMatrixToList(const AdjacencyMatrixGraph& src, AdjacencyListGraph& dest) {
    dest.init(src.vertices, src.isDirected);
    for (int i = 0; i < src.vertices; ++i) {
        for (int j = src.vertices - 1; j >= 0; --j) {
            if (src.adjMatrix[i][j]) {
                dest.addEdgeDirect(i, j, src.weightMatrix[i][j]);
            }
        }
    }
}

void convertListToMatrix(const AdjacencyListGraph& src, AdjacencyMatrixGraph& dest) {
    dest.init(src.vertices, src.isDirected);
    for (int i = 0; i < src.vertices; ++i) {
        AdjListNode* curr = src.headArray[i];
        while (curr != nullptr) {
            dest.adjMatrix[i][curr->target] = true;
            dest.weightMatrix[i][curr->target] = curr->weight;
            curr = curr->next;
        }
    }
}

void printListGraph(const AdjacencyListGraph& graph) {
    std::cout << "Adjacency Lists (" << (graph.isDirected ? "Directed" : "Undirected") << "):\n";
    for (int i = 0; i < graph.vertices; ++i) {
        std::cout << "Vertex " << i << ":";
        AdjListNode* curr = graph.headArray[i];
        if (curr == nullptr) std::cout << " empty";
        while (curr != nullptr) {
            std::cout << " -> " << curr->target << " (w:" << curr->weight << ")";
            curr = curr->next;
        }
        std::cout << "\n";
    }
}