#ifndef FASTGREEDY_H
#define FASTGREEDY_H

#define MAX_NODES 34

double fast_greedy(int n,
                   int adj[MAX_NODES][MAX_NODES],
                   int m,
                   int degree[MAX_NODES],
                   int community[MAX_NODES]);

void print_communities(int n, int community[MAX_NODES]);

#endif