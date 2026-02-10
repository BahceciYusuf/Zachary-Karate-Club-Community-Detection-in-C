
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "label.h"
#include "modularity.h"

#define MAX_LPA_ITER 100
#define LPA_RUNS 10 // Algoritmayi kac defa calistiracak
static int lpa_rand_initialized = 0;

static void copy_array_local(int n, int src[MAX_NODES], int dest[MAX_NODES])
{

    for (int i = 0; i < n; i++)
    {
        dest[i] = src[i];
    }
}

static void relabel_lpa(int n, int community[MAX_NODES])
{
    int map[MAX_NODES];
    int i, next_id = 0;

    for (i = 0; i < MAX_NODES; i++)
    {
        map[i] = -1;
    }

    for (i = 0; i < n; i++)
    {
        int c = community[i];
        if (map[c] == -1)
        {
            map[c] = next_id++;
        }
        community[i] = map[c];
    }
}

static void shuffle_nodes(int n, int node_order[MAX_NODES])
{

    for (int i = 0; i < n; i++)
    {
        int r = rand() % n;
        int tmp = node_order[i];
        node_order[i] = node_order[r];
        node_order[r] = tmp;
    }
}

static double run_lpa_once(int n,
                           int adj[MAX_NODES][MAX_NODES],
                           int m,
                           int degree[MAX_NODES],
                           int community[MAX_NODES])
{
    int i, j, k, iter;
    int label_count[MAX_NODES];
    int changed;
    int node_order[MAX_NODES];

    for (i = 0; i < n; i++)
    {
        community[i] = i;
        node_order[i] = i;
    }

    for (iter = 0; iter < MAX_LPA_ITER; iter++)
    {
        shuffle_nodes(n, node_order);
        changed = 0;

        for (int t = 0; t < n; t++)
        {
            i = node_order[t];
            if (degree[i] == 0)
                continue;

            for (k = 0; k < n; k++)
                label_count[k] = 0;

            for (j = 0; j < n; j++)
            {
                if (adj[i][j])
                {
                    label_count[community[j]]++;
                }
            }

            int max_votes = 0;
            for (k = 0; k < n; k++)
            {
                if (label_count[k] > max_votes)
                {
                    max_votes = label_count[k];
                }
            }

            if (label_count[community[i]] == max_votes)
            {
                continue;
            }

            int best_label = community[i];
            for (k = 0; k < n; k++)
            {
                if (label_count[k] == max_votes)
                {
                    best_label = k;
                    break;
                }
            }

            if (best_label != community[i])
            {
                community[i] = best_label;
                changed = 1;
            }
        }

        if (!changed)
            break;
    }

    relabel_lpa(n, community);
    return compute_modularity(n, adj, m, degree, community);
}

double label_propagation(int n,
                         int adj[MAX_NODES][MAX_NODES],
                         int m,
                         int degree[MAX_NODES],
                         int community[MAX_NODES])
{
    int r;
    double best_Q = -100.0;
    int best_comm[MAX_NODES];
    int current_comm[MAX_NODES];

    if (!lpa_rand_initialized)
    {
        srand((unsigned int)time(NULL));
        lpa_rand_initialized = 1;
    }

    for (r = 0; r < LPA_RUNS; r++)
    {

        double current_Q = run_lpa_once(n, adj, m, degree, current_comm);

        if (current_Q > best_Q || r == 0)
        {
            best_Q = current_Q;
            copy_array_local(n, current_comm, best_comm);
        }
    }

    copy_array_local(n, best_comm, community);

    return best_Q;
}