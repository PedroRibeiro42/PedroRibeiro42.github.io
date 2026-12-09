// -------------------------------------------------------------
// Algorithms and Data Structures 2026/2027 - LEIC (FCUP/FEUP)
// http://www.dcc.fc.up.pt/~pribeiro/aulas/aed2627/
// -------------------------------------------------------------
// A simple lightweight graph class
// Last update: 18/11/2026
// -------------------------------------------------------------

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <queue>

class Graph {
  struct Edge {
    int dest;   // Destination node
    int weight; // An integer weight
  };

  struct Node {
    std::list<Edge> adj; // The list of outgoing edges (to adjacent nodes)
    bool visited;        // Has the node been visited in a graph traversal?
  };

  int n;                   // Graph size (vertices are numbered from 1 to n)
  bool hasDir;             // false: undirected; true: directed
  std::vector<Node> nodes; // The list of nodes being represented

public:
  // Constructor: nr nodes and direction (default: undirected)
  Graph(int num, bool dir = false) : n(num), hasDir(dir), nodes(num + 1) {}

  // Number of nodes
  int size() const {
    return n;
  }

  // Add edge from source to destination with a certain weight
  void addEdge(int src, int dest, int weight = 1) {
    if (src < 1 || src > n || dest < 1 || dest > n) return;
    nodes[src].adj.push_back({dest, weight});
    if (!hasDir) nodes[dest].adj.push_back({src, weight});
  }

  // --------------------------------------------------------------

  // Read a graph in the format:
  // nr_nodes directed/undirected weighted/unweighted
  // nr_edges
  // src_1 dest_1 <weight_1>
  // src_2 dest_2 <weight_2>
  // ...
  // src_n dest_n <weight_n>
  static Graph *readGraph() {
    int n;
    std::string sdirection, sweight;
    std::cin >> n >> sdirection >> sweight;
    bool directed = (sdirection == "directed");
    bool weighted = (sweight == "weighted");

    Graph *g = new Graph(n, directed);
    int e;
    std::cin >> e;
    for (int i = 0; i < e; i++) {
      int u, v, w = 1;
      std::cin >> u >> v;
      if (weighted) std::cin >> w;
      g->addEdge(u, v, w);
    }
    return g;
  }

  // Mark all nodes as unvisited
  void clearVisited() {
    for (int v = 1; v <= n; v++) nodes[v].visited = false;
  }

  // --------------------------------------------------------------
  // Depth-First Search (DFS): example implementation
  // (same pattern as in binary trees: a main method + a recursive helper)
  // --------------------------------------------------------------
  void dfs(int v) {
    std::cout << "dfs(" << v << "):";
    clearVisited();
    dfsVisit(v);
    std::cout << std::endl;
  }

  // Recursive helper: visit v and everything reachable from it
  // that was not yet visited (does not clear the visited marks)
  void dfsVisit(int v) {
    std::cout << " " << v; // show node order
    nodes[v].visited = true;
    for (const Edge &e : nodes[v].adj) {
      int w = e.dest;
      if (!nodes[w].visited)
        dfsVisit(w);
    }
  }

  // --------------------------------------------------------------
  // Breadth-First Search (BFS): example implementation
  // --------------------------------------------------------------
  void bfs(int v) {
    std::cout << "bfs(" << v << "):";
    clearVisited();
    std::queue<int> q; // queue of nodes still to be processed
    q.push(v);
    nodes[v].visited = true;
    while (!q.empty()) { // while there are still nodes to process
      int u = q.front(); q.pop();
      std::cout << " " << u; // show node order
      for (const Edge &e : nodes[u].adj) {
        int w = e.dest;
        if (!nodes[w].visited) {
          q.push(w);
          nodes[w].visited = true;
        }
      }
    }
    std::cout << std::endl;
  }

  // ---------------------------------------------------------
  // TODO: put the functions you need to implement below this
  // ---------------------------------------------------------


};

#endif
