#include <stdio.h>
#include "graph.h"
#include "fastgreedy.h"
#include "louvain.h"
#include "modularity.h"
#include "myalgo.h"
#include "label.h"

int main(void)
{
    int adj[MAX_NODES][MAX_NODES];
    int degree[MAX_NODES];
    int community[MAX_NODES];
    int n, m;

    if (!read_graph("data/karate_edges.txt", adj, &n, &m, degree))
    {
        return 1;
    }

    printf("Graf yuklendi: N = %d, m = %d\n", n, m);

    /* FASTGREEDY */
    double Q_fg = fast_greedy(n, adj, m, degree, community);
    printf("\n=== FastGreedy Sonuc ===\n");
    printf("Modularity Q = %.6f\n", Q_fg);
    print_communities(n, community);

    /* LOUVAIN */
    double Q_lv = louvain(n, adj, m, degree, community);
    printf("\n=== Louvain Sonuc ===\n");
    printf("Modularity Q = %.6f\n", Q_lv);
    print_communities(n, community);

    /* LABEL PROPAGATION */
    double Q_lpa = label_propagation(n, adj, m, degree, community);
    printf("\n=== Label Propagation Sonuc ===\n");
    printf("Modularity Q = %.6f\n", Q_lpa);
    print_communities(n, community);

    /* MY ALGO */
    double Q_my = common_neighbor_clustering(n, adj, m, degree, community);
    printf("\n=== Ozel Algoritma (Common Neighbor) ===\n");
    printf("Modularity Q = %.6f\n", Q_my);
    print_communities(n, community);

    return 0;
}