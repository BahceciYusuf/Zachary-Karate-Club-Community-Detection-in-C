
#ifndef LOUVAIN_H
#define LOUVAIN_H

#define MAX_NODES 34

double louvain(int n,
               int adj[MAX_NODES][MAX_NODES],
               int m,
               int degree[MAX_NODES],
               int community[MAX_NODES]);

#endif