// Graph.h - Weighted undirected graph (adjacency list) + BFS, DFS, Dijkstra
#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <iostream>
#include "Models.h"
#include "Queues.h"
#include "LinkedList_Stack.h"

const double INF = 1e18;

// Edge stored in a singly linked list hanging off each vertex.
struct EdgeNode {
    int to;
    double distKm;
    int timeMin;
    EdgeNode* next;
    EdgeNode(int t, double d, int m, EdgeNode* n) : to(t), distKm(d), timeMin(m), next(n) {}
};

struct Vertex {
    Location loc;
    EdgeNode* head;
    Vertex() : head(nullptr) {}
};

// Result of a single-source Dijkstra run.
class ShortestPaths {
public:
    int n;
    int source;
    double* dist;     // best distance in km from source (INF if unreachable)
    int* eta;         // travel minutes along that best-distance path
    int* parent;      // predecessor on the best path (-1 for source/unreachable)
    ShortestPaths(int size, int src) : n(size), source(src) {
        dist = new double[n]; eta = new int[n]; parent = new int[n];
        for (int i = 0; i < n; i++) { dist[i] = INF; eta[i] = 0; parent[i] = -1; }
    }
    ~ShortestPaths() { delete[] dist; delete[] eta; delete[] parent; }
    ShortestPaths(const ShortestPaths&) = delete;
    ShortestPaths& operator=(const ShortestPaths&) = delete;
    bool reachable(int v) const { return v >= 0 && v < n && dist[v] < INF; }
};
