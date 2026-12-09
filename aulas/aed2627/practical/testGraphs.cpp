// -------------------------------------------------------------
// Algorithms and Data Structures 2026/2027 - LEIC (FCUP/FEUP)
// http://www.dcc.fc.up.pt/~pribeiro/aulas/aed2627/
// -------------------------------------------------------------
// Example of how to use the Graph class
// Last update: 18/11/2026
// -------------------------------------------------------------

#include "graph.h"

int main() {
  // Read a graph from standard input
  Graph *g = Graph::readGraph();

  // Print a DFS and a BFS starting on node 1
  g->dfs(1);
  g->bfs(1);

  delete g;
  return 0;
}
