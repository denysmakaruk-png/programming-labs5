#include "../include/Algorithms.h"
#include "../include/Queue.h"
#include <iostream>
#include <string>

const int INF = 1000000000;

static void sortNeighborsByWeight(int* neighbors, int* weights, int count) {
    for (int i = 0; i < count - 1; ++i) {
        for (int j = 0; j < count - i - 1; ++j) {
            if (weights[j] > weights[j + 1]) {
                int tempW = weights[j]; weights[j] = weights[j + 1]; weights[j + 1] = tempW;
                int tempN = neighbors[j]; neighbors[j] = neighbors[j + 1]; neighbors[j + 1] = tempN;
            }
        }
    }
}

int findComponentsMatrix(const AdjacencyMatrixGraph& graph, bool verbose) {
    bool* visited = new bool[graph.vertices]{false};
    Queue q; q.init(graph.vertices);
    int comp = 0;
    for (int i = 0; i < graph.vertices; ++i) {
        if (!visited[i]) {
            comp++;
            if (verbose) std::cout << "Component " << comp << ": ";
            visited[i] = true; q.push(i);
            while (!q.isEmpty()) {
                int curr = q.pop();
                if (verbose) std::cout << curr << " ";
                for (int j = 0; j < graph.vertices; ++j) {
                    if (graph.adjMatrix[curr][j] && !visited[j]) { visited[j] = true; q.push(j); }
                }
            }
            if (verbose) std::cout << "\n";
        }
    }
    delete[] visited; q.free();
    return comp;
}

int findComponentsList(const AdjacencyListGraph& graph, bool verbose) {
    bool* visited = new bool[graph.vertices]{false};
    Queue q; q.init(graph.vertices);
    int comp = 0;
    for (int i = 0; i < graph.vertices; ++i) {
        if (!visited[i]) {
            comp++;
            if (verbose) std::cout << "Component " << comp << ": ";
            visited[i] = true; q.push(i);
            while (!q.isEmpty()) {
                int curr = q.pop();
                if (verbose) std::cout << curr << " ";
                AdjListNode* edge = graph.headArray[curr];
                while (edge != nullptr) {
                    if (!visited[edge->target]) { visited[edge->target] = true; q.push(edge->target); }
                    edge = edge->next;
                }
            }
            if (verbose) std::cout << "\n";
        }
    }
    delete[] visited; q.free();
    return comp;
}

void runBFSMatrix(const AdjacencyMatrixGraph& graph, int startNode, bool sortByWeight) {
    bool* visited = new bool[graph.vertices]{false};
    Queue q; q.init(graph.vertices);
    visited[startNode] = true; q.push(startNode);
    std::cout << "BFS (Matrix, weight_sorted=" << (sortByWeight?"true":"false") << "): ";
    int* neighbors = new int[graph.vertices];
    int* weights = new int[graph.vertices];
    while (!q.isEmpty()) {
        int curr = q.pop(); std::cout << curr << " ";
        int count = 0;
        for (int j = 0; j < graph.vertices; ++j) {
            if (graph.adjMatrix[curr][j]) { neighbors[count] = j; weights[count] = graph.weightMatrix[curr][j]; count++; }
        }
        if (sortByWeight) sortNeighborsByWeight(neighbors, weights, count);
        for (int i = 0; i < count; ++i) {
            if (!visited[neighbors[i]]) { visited[neighbors[i]] = true; q.push(neighbors[i]); }
        }
    }
    std::cout << "\n";
    delete[] visited; delete[] neighbors; delete[] weights; q.free();
}

void runBFSList(const AdjacencyListGraph& graph, int startNode, bool sortByWeight) {
    bool* visited = new bool[graph.vertices]{false};
    Queue q; q.init(graph.vertices);
    visited[startNode] = true; q.push(startNode);
    std::cout << "BFS (List, weight_sorted=" << (sortByWeight?"true":"false") << "): ";
    int* neighbors = new int[graph.vertices];
    int* weights = new int[graph.vertices];
    while (!q.isEmpty()) {
        int curr = q.pop(); std::cout << curr << " ";
        int count = 0;
        AdjListNode* edge = graph.headArray[curr];
        while (edge != nullptr) { neighbors[count] = edge->target; weights[count] = edge->weight; count++; edge = edge->next; }
        if (!sortByWeight) {
            for (int i = 0; i < count / 2; ++i) {
                int tn = neighbors[i]; neighbors[i] = neighbors[count-1-i]; neighbors[count-1-i] = tn;
                int tw = weights[i]; weights[i] = weights[count-1-i]; weights[count-1-i] = tw;
            }
        } else sortNeighborsByWeight(neighbors, weights, count);
        for (int i = 0; i < count; ++i) {
            if (!visited[neighbors[i]]) { visited[neighbors[i]] = true; q.push(neighbors[i]); }
        }
    }
    std::cout << "\n";
    delete[] visited; delete[] neighbors; delete[] weights; q.free();
}

void runDijkstraMatrix(const AdjacencyMatrixGraph& graph, int src, int target) {
    int* dist = new int[graph.vertices];
    bool* visited = new bool[graph.vertices]{false};
    for (int i = 0; i < graph.vertices; ++i) dist[i] = INF;
    dist[src] = 0;
    for (int count = 0; count < graph.vertices - 1; ++count) {
        int minDist = INF, u = -1;
        for (int v = 0; v < graph.vertices; ++v) { if (!visited[v] && dist[v] <= minDist) { minDist = dist[v]; u = v; } }
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;
        for (int v = 0; v < graph.vertices; ++v) {
            if (!visited[v] && graph.adjMatrix[u][v] && dist[u] + graph.weightMatrix[u][v] < dist[v]) { dist[v] = dist[u] + graph.weightMatrix[u][v]; }
        }
    }
    if (target != -1) std::cout << "Dijkstra " << src << "->" << target << ": " << (dist[target]==INF?"INF":std::to_string(dist[target])) << "\n";
    else {
        for (int i = 0; i < graph.vertices; ++i) std::cout << "  Node " << src << " -> " << i << " = " << (dist[i]==INF?"INF":std::to_string(dist[i])) << "\n";
    }
    delete[] dist; delete[] visited;
}

void runDijkstraList(const AdjacencyListGraph& graph, int src, int target) {
    int* dist = new int[graph.vertices];
    bool* visited = new bool[graph.vertices]{false};
    for (int i = 0; i < graph.vertices; ++i) dist[i] = INF;
    dist[src] = 0;
    for (int count = 0; count < graph.vertices - 1; ++count) {
        int minDist = INF, u = -1;
        for (int v = 0; v < graph.vertices; ++v) { if (!visited[v] && dist[v] <= minDist) { minDist = dist[v]; u = v; } }
        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;
        AdjListNode* edge = graph.headArray[u];
        while (edge != nullptr) {
            if (!visited[edge->target] && dist[u] + edge->weight < dist[edge->target]) { dist[edge->target] = dist[u] + edge->weight; }
            edge = edge->next;
        }
    }
    if (target != -1) std::cout << "Dijkstra " << src << "->" << target << ": " << (dist[target]==INF?"INF":std::to_string(dist[target])) << "\n";
    else {
        for (int i = 0; i < graph.vertices; ++i) std::cout << "  Node " << src << " -> " << i << " = " << (dist[i]==INF?"INF":std::to_string(dist[i])) << "\n";
    }
    delete[] dist; delete[] visited;
}

void runKahnMatrix(const AdjacencyMatrixGraph& graph) {
    if (!graph.isDirected) { std::cout << "Kahn requires directed graph.\n"; return; }
    int* inDegree = new int[graph.vertices]{0};
    for (int i = 0; i < graph.vertices; ++i) for (int j = 0; j < graph.vertices; ++j) if (graph.adjMatrix[i][j]) inDegree[j]++;
    Queue q; q.init(graph.vertices);
    for (int i = 0; i < graph.vertices; ++i) if (inDegree[i] == 0) q.push(i);
    std::cout << "Kahn Sort (Matrix): ";
    int visited = 0;
    while (!q.isEmpty()) {
        int u = q.pop(); std::cout << u << " "; visited++;
        for (int v = 0; v < graph.vertices; ++v) { if (graph.adjMatrix[u][v] && --inDegree[v] == 0) q.push(v); }
    }
    if (visited != graph.vertices) std::cout << "(Cycle detected!)";
    std::cout << "\n"; delete[] inDegree; q.free();
}

void runKahnList(const AdjacencyListGraph& graph) {
    if (!graph.isDirected) { std::cout << "Kahn requires directed graph.\n"; return; }
    int* inDegree = new int[graph.vertices]{0};
    for (int i = 0; i < graph.vertices; ++i) {
        AdjListNode* edge = graph.headArray[i];
        while (edge != nullptr) { inDegree[edge->target]++; edge = edge->next; }
    }
    Queue q; q.init(graph.vertices);
    for (int i = 0; i < graph.vertices; ++i) if (inDegree[i] == 0) q.push(i);
    std::cout << "Kahn Sort (List): ";
    int visited = 0;
    while (!q.isEmpty()) {
        int u = q.pop(); std::cout << u << " "; visited++;
        AdjListNode* edge = graph.headArray[u];
        while (edge != nullptr) { if (--inDegree[edge->target] == 0) q.push(edge->target); edge = edge->next; }
    }
    if (visited != graph.vertices) std::cout << "(Cycle detected!)";
    std::cout << "\n"; delete[] inDegree; q.free();
}

void runSpanningTreeMatrix(const AdjacencyMatrixGraph& graph, int startNode) {
    bool* visited = new bool[graph.vertices]{false};
    Queue q; q.init(graph.vertices);
    visited[startNode] = true; q.push(startNode);
    std::cout << "BFS Spanning Tree (Matrix):\n";
    int weight = 0;
    while (!q.isEmpty()) {
        int curr = q.pop();
        for (int j = 0; j < graph.vertices; ++j) {
            if (graph.adjMatrix[curr][j] && !visited[j]) {
                visited[j] = true; q.push(j);
                std::cout << "  " << curr << " - " << j << " (w:" << graph.weightMatrix[curr][j] << ")\n";
                weight += graph.weightMatrix[curr][j];
            }
        }
    }
    std::cout << "  Total Weight: " << weight << "\n"; delete[] visited; q.free();
}

void runSpanningTreeList(const AdjacencyListGraph& graph, int startNode) {
    bool* visited = new bool[graph.vertices]{false};
    Queue q; q.init(graph.vertices);
    visited[startNode] = true; q.push(startNode);
    std::cout << "BFS Spanning Tree (List):\n";
    int weight = 0;
    while (!q.isEmpty()) {
        int curr = q.pop();
        AdjListNode* edge = graph.headArray[curr];
        while (edge != nullptr) {
            if (!visited[edge->target]) {
                visited[edge->target] = true; q.push(edge->target);
                std::cout << "  " << curr << " - " << edge->target << " (w:" << edge->weight << ")\n";
                weight += edge->weight;
            }
            edge = edge->next;
        }
    }
    std::cout << "  Total Weight: " << weight << "\n"; delete[] visited; q.free();
}

void runPrimMSTMatrix(const AdjacencyMatrixGraph& graph) {
    if (graph.isDirected) { std::cout << "Prim requires undirected graph.\n"; return; }
    int* parent = new int[graph.vertices];
    int* key = new int[graph.vertices];
    bool* mst = new bool[graph.vertices]{false};
    for (int i = 0; i < graph.vertices; ++i) { key[i] = INF; parent[i] = -1; }
    key[0] = 0;
    for (int count = 0; count < graph.vertices - 1; ++count) {
        int minKey = INF, u = -1;
        for (int v = 0; v < graph.vertices; ++v) { if (!mst[v] && key[v] < minKey) { minKey = key[v]; u = v; } }
        if (u == -1 || key[u] == INF) break;
        mst[u] = true;
        for (int v = 0; v < graph.vertices; ++v) {
            if (graph.adjMatrix[u][v] && !mst[v] && graph.weightMatrix[u][v] < key[v]) { parent[v] = u; key[v] = graph.weightMatrix[u][v]; }
        }
    }
    std::cout << "Prim MST (Matrix):\n";
    int total = 0;
    for (int i = 1; i < graph.vertices; ++i) {
        if (parent[i] != -1) { std::cout << "  " << parent[i] << " - " << i << " (w:" << graph.weightMatrix[i][parent[i]] << ")\n"; total += graph.weightMatrix[i][parent[i]]; }
    }
    std::cout << "  Total MST Weight: " << total << "\n"; delete[] parent; delete[] key; delete[] mst;
}

void runPrimMSTList(const AdjacencyListGraph& graph) {
    if (graph.isDirected) { std::cout << "Prim requires undirected graph.\n"; return; }
    int* parent = new int[graph.vertices];
    int* key = new int[graph.vertices];
    bool* mst = new bool[graph.vertices]{false};
    for (int i = 0; i < graph.vertices; ++i) { key[i] = INF; parent[i] = -1; }
    key[0] = 0;
    for (int count = 0; count < graph.vertices - 1; ++count) {
        int minKey = INF, u = -1;
        for (int v = 0; v < graph.vertices; ++v) { if (!mst[v] && key[v] < minKey) { minKey = key[v]; u = v; } }
        if (u == -1 || key[u] == INF) break;
        mst[u] = true;
        AdjListNode* edge = graph.headArray[u];
        while (edge != nullptr) {
            if (!mst[edge->target] && edge->weight < key[edge->target]) { parent[edge->target] = u; key[edge->target] = edge->weight; }
            edge = edge->next;
        }
    }
    std::cout << "Prim MST (List):\n";
    int total = 0;
    for (int i = 1; i < graph.vertices; ++i) {
        if (parent[i] != -1) { std::cout << "  " << parent[i] << " - " << i << " (w:" << key[i] << ")\n"; total += key[i]; }
    }
    std::cout << "  Total MST Weight: " << total << "\n"; delete[] parent; delete[] key; delete[] mst;
}