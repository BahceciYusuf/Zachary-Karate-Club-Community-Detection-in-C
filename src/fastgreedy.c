#include <stdio.h>
#include "fastgreedy.h"
#include "modularity.h"

static void copy_array_int(int n, int src[MAX_NODES], int dest[MAX_NODES])
{
    int i;
    for (i = 0; i < n; i++)
        dest[i] = src[i];
}

int collect_communities(int n, int community[MAX_NODES], int comm_ids[MAX_NODES])
{
    int i, j, found, count = 0;

    for (i = 0; i < n; i++)
    {
        int c = community[i];
        found = 0;
        for (j = 0; j < count; j++)
        {
            if (comm_ids[j] == c)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            comm_ids[count++] = c;
        }
    }
    return count;
}

static void merge_communities(int n, int community[MAX_NODES], int c1, int c2)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (community[i] == c2)
        {
            community[i] = c1;
        }
    }
}

static void relabel_communities(int n, int community[MAX_NODES])
{
    int new_id[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++)
    {
        new_id[i] = -1;
    }

    int next_id = 0;
    for (int i = 0; i < n; i++)
    {
        int c = community[i];
        if (new_id[c] == -1)
        {
            new_id[c] = next_id;
            next_id++;
        }
    }

    for (int i = 0; i < n; i++)
    {
        community[i] = new_id[community[i]];
    }
}

double fast_greedy(int n,
                   int adj[MAX_NODES][MAX_NODES],
                   int m,
                   int degree[MAX_NODES],
                   int community[MAX_NODES])
{
    for (int i = 0; i < n; i++)
    {
        community[i] = i;
    }

    double currentQ = compute_modularity(n, adj, m, degree, community);

    while (1)
    {
        int comm_ids[n];
        int comm_count = collect_communities(n, community, comm_ids);

        double best_deltaQ = 0.0;
        int best_c1 = -1, best_c2 = -1;

        for (int a = 0; a < comm_count; a++)
        {
            for (int b = a + 1; b < comm_count; b++)
            {
                int c1 = comm_ids[a];
                int c2 = comm_ids[b];

                int temp_comm[MAX_NODES];
                copy_array_int(n, community, temp_comm);
                merge_communities(n, temp_comm, c1, c2);

                double newQ = compute_modularity(n, adj, m, degree, temp_comm);
                double deltaQ = newQ - currentQ;

                if (deltaQ > best_deltaQ)
                {
                    best_deltaQ = deltaQ;
                    best_c1 = c1;
                    best_c2 = c2;
                }
            }
        }

        if (best_deltaQ <= 0.0 || best_c1 == -1)
        {

            break;
        }

        merge_communities(n, community, best_c1, best_c2);
        currentQ += best_deltaQ;
    }

    relabel_communities(n, community);
    return currentQ;
}
