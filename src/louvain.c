#include <stdio.h>
#include "louvain.h"
#include "modularity.h"

#define MAX_LEVELS 10

static double compute_modularity_weighted(int n,
                                          double adjW[MAX_NODES][MAX_NODES],
                                          double degreeW[MAX_NODES],
                                          double mW,
                                          int community[MAX_NODES])
{
    int i, j;
    double two_m = 2.0 * mW;
    double Q = 0.0;

    if (mW == 0.0)
        return 0.0;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (community[i] == community[j])
            {
                double Aij = adjW[i][j];
                double expected = (degreeW[i] * degreeW[j]) / two_m;
                Q += (Aij - expected);
            }
        }
    }
    Q /= two_m;
    return Q;
}

static void copy_int_array(int n, int src[MAX_NODES], int dest[MAX_NODES])
{
    int i;
    for (i = 0; i < n; i++)
        dest[i] = src[i];
}

int louvain_one_level(int n,
                      double adjW[MAX_NODES][MAX_NODES],
                      double degreeW[MAX_NODES],
                      double mW,
                      int community[MAX_NODES])
{
    int any_moved = 0;

    for (int i = 0; i < n; i++)
    {
        community[i] = i;
    }

    double currentQ = compute_modularity_weighted(n, adjW, degreeW, mW, community);

    int improved = 1;
    while (improved)
    {
        improved = 0;

        for (int i = 0; i < n; i++)
        {
            int orig_comm = community[i];
            int best_comm = orig_comm;
            double best_delta = 0.0;

            for (int j = 0; j < n; j++)
            {
                if (adjW[i][j] <= 0.0)
                    continue;

                int target_comm = community[j];
                if (target_comm == orig_comm)
                    continue;

                int temp_comm[MAX_NODES];
                copy_int_array(n, community, temp_comm);
                temp_comm[i] = target_comm;

                double newQ = compute_modularity_weighted(n, adjW, degreeW, mW, temp_comm);
                double deltaQ = newQ - currentQ;

                if (deltaQ > best_delta)
                {
                    best_delta = deltaQ;
                    best_comm = target_comm;
                }
            }

            if (best_comm != orig_comm && best_delta > 0.0)
            {
                community[i] = best_comm;
                currentQ += best_delta;
                improved = 1;
                any_moved = 1;
            }
        }
    }

    return any_moved;
}

static void relabel_communities_int(int n, int community[MAX_NODES])
{
    int i;
    int new_id[MAX_NODES];

    for (i = 0; i < MAX_NODES; i++)
    {
        new_id[i] = -1;
    }

    int next_id = 0;
    for (i = 0; i < n; i++)
    {
        int c = community[i];
        if (new_id[c] == -1)
        {
            new_id[c] = next_id;
            next_id++;
        }
    }

    for (i = 0; i < n; i++)
    {
        community[i] = new_id[community[i]];
    }
}

void build_coarse_graph(int n,
                        double adjW[MAX_NODES][MAX_NODES],
                        int community[MAX_NODES],
                        double adjW_new[MAX_NODES][MAX_NODES],
                        double degreeW_new[MAX_NODES],
                        int *n_new,
                        double *mW_new)
{
    int i, j;

    relabel_communities_int(n, community);

    int comm_map[MAX_NODES];
    for (i = 0; i < n; i++)
    {
        comm_map[i] = community[i];
    }

    int max_comm = -1;
    for (i = 0; i < n; i++)
    {
        if (comm_map[i] > max_comm)
            max_comm = comm_map[i];
    }
    int new_n = max_comm + 1;

    for (i = 0; i < new_n; i++)
    {
        degreeW_new[i] = 0.0;
        for (j = 0; j < new_n; j++)
        {
            adjW_new[i][j] = 0.0;
        }
    }

    for (i = 0; i < n; i++)
    {
        int ci = comm_map[i];
        for (j = 0; j < n; j++)
        {
            double w = adjW[i][j];
            if (w <= 0.0)
                continue;

            int cj = comm_map[j];
            adjW_new[ci][cj] += w;
        }
    }

    double sumW = 0.0;
    for (i = 0; i < new_n; i++)
    {
        double d = 0.0;
        for (j = 0; j < new_n; j++)
        {
            d += adjW_new[i][j];
        }
        degreeW_new[i] = d;
        sumW += d;
    }
    *mW_new = sumW / 2.0;
    *n_new = new_n;
}

double louvain(int n,
               int adj[MAX_NODES][MAX_NODES],
               int m,
               int degree[MAX_NODES],
               int community[MAX_NODES])
{
    int i, j;

    double adjW[MAX_NODES][MAX_NODES];
    double degreeW[MAX_NODES];
    double mW;

    int n0 = n;
    int m0 = m;

    for (i = 0; i < n0; i++)
    {
        double d = 0.0;
        for (j = 0; j < n0; j++)
        {
            adjW[i][j] = (double)adj[i][j];
            d += adjW[i][j];
        }
        degreeW[i] = d;
    }

    double sumW = 0.0;
    for (i = 0; i < n0; i++)
    {
        sumW += degreeW[i];
    }
    mW = sumW / 2.0;

    int node_level[MAX_LEVELS][MAX_NODES];
    for (i = 0; i < n0; i++)
    {
        node_level[0][i] = i;
    }

    int n_current = n0;
    double adjW_current[MAX_NODES][MAX_NODES];
    double degreeW_current[MAX_NODES];

    for (i = 0; i < n_current; i++)
    {
        degreeW_current[i] = degreeW[i];
        for (j = 0; j < n_current; j++)
        {
            adjW_current[i][j] = adjW[i][j];
        }
    }
    double mW_current = mW;

    int level = 0;
    int community_current[MAX_NODES];

    while (1)
    {
        if (level >= MAX_LEVELS - 1)
        {
            break;
        }

        int moved = louvain_one_level(n_current,
                                      adjW_current,
                                      degreeW_current,
                                      mW_current,
                                      community_current);

        if (!moved)
        {

            break;
        }

        double adjW_next[MAX_NODES][MAX_NODES];
        double degreeW_next[MAX_NODES];
        double mW_next;
        int n_next;

        build_coarse_graph(n_current,
                           adjW_current,
                           community_current,
                           adjW_next,
                           degreeW_next,
                           &n_next,
                           &mW_next);

        for (i = 0; i < n0; i++)
        {
            int old_node = node_level[level][i];
            int comm_of_old_node = community_current[old_node];
            node_level[level + 1][i] = comm_of_old_node;
        }

        n_current = n_next;
        mW_current = mW_next;
        for (i = 0; i < n_current; i++)
        {
            degreeW_current[i] = degreeW_next[i];
            for (j = 0; j < n_current; j++)
            {
                adjW_current[i][j] = adjW_next[i][j];
            }
        }

        level++;
    }

    int final_comm[MAX_NODES];
    for (i = 0; i < n0; i++)
    {
        int node_at_level = node_level[level][i];
        final_comm[i] = community_current[node_at_level];
    }

    relabel_communities_int(n0, final_comm);

    for (i = 0; i < n0; i++)
    {
        community[i] = final_comm[i];
    }

    double Q_final = compute_modularity(n0, adj, m0, degree, community);
    return Q_final;
}