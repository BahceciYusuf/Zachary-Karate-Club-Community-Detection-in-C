#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NODES 34 /* Zachary Karate Kulubu sabit: 34 dugum */

int read_graph(const char *filename,
               int adj[MAX_NODES][MAX_NODES],
               int *n, /* gercek dugum sayisi */
               int *m, /* edge sayisi */
               int degree[MAX_NODES]);

void print_adjacency_matrix(int n, int adj[MAX_NODES][MAX_NODES]);

#endif