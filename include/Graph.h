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


class Graph {
    Vertex* verts;
    int vCount;      // number of vertex slots in use (ids 0..vCount-1)
    int vCap;

    struct HeapItem { double d; int v; HeapItem() : d(0), v(0) {} HeapItem(double dd, int vv) : d(dd), v(vv) {} };
    struct HeapLess { bool operator()(const HeapItem& a, const HeapItem& b) const { return a.d < b.d; } };

    void ensureCap(int need) {
        if (need <= vCap) return;
        int nc = vCap;
        while (nc < need) nc *= 2;
        Vertex* nv = new Vertex[nc];
        for (int i = 0; i < vCount; i++) nv[i] = verts[i];   // shallow copy of head pointers
        delete[] verts;
        verts = nv;
        vCap = nc;
    }
    EdgeNode* findEdge(int a, int b) const {
        for (EdgeNode* e = verts[a].head; e; e = e->next) if (e->to == b) return e;
        return nullptr;
    }
    bool unlinkEdge(int a, int b, double& d, int& t) {   // remove a->b only
        EdgeNode* cur = verts[a].head;
        EdgeNode* prev = nullptr;
        while (cur) {
            if (cur->to == b) {
                d = cur->distKm; t = cur->timeMin;
                if (prev) prev->next = cur->next; else verts[a].head = cur->next;
                delete cur;
                return true;
            }
            prev = cur; cur = cur->next;
        }
        return false;
    }
    // recursive DFS helper
    void dfsVisit(int v, bool* seen, int& cnt) const {
        seen[v] = true;
        cnt++;
        for (EdgeNode* e = verts[v].head; e; e = e->next)
            if (!seen[e->to] && verts[e->to].loc.active) dfsVisit(e->to, seen, cnt);
    }
    // recursive path builder: print the parent chain source -> ... -> v
    void pathRec(const ShortestPaths& sp, int v, string& out) const {
        if (sp.parent[v] == -1) { out += verts[v].loc.name; return; }   // base case
        pathRec(sp, sp.parent[v], out);
        out += " -> " + verts[v].loc.name;
    }
};