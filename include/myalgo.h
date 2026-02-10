#ifndef MYALGO_H
#define MYALGO_H

#define MAX_NODES 34

double common_neighbor_clustering(int n,
                                  int adj[MAX_NODES][MAX_NODES],
                                  int m,
                                  int degree[MAX_NODES],
                                  int community[MAX_NODES]);

#endif