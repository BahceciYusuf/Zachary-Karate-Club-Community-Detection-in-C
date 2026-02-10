/* label.h */

#ifndef LABEL_H
#define LABEL_H

#include "graph.h" /* MAX_NODES ve adjacency icin */

double label_propagation(int n,
                         int adj[MAX_NODES][MAX_NODES],
                         int m,
                         int degree[MAX_NODES],
                         int community[MAX_NODES]);

#endif