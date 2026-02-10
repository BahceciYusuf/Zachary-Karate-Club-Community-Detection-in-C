#include <stdio.h>
#include "myalgo.h"
#include "modularity.h"

/* iki dugum arasindaki komusu sayisini hesapla */
static int common_neighbors(int n, int adj[MAX_NODES][MAX_NODES], int i, int j) // Verilen 2 node ile de bagi olan node sayisini hesaplar.
{
    int count = 0;
    int k;
    for (k = 0; k < n; k++)
    {
        if (adj[i][k] && adj[j][k])
        {
            count++;
        }
    }
    return count;
}

/* community dizisinde c2 olanlari c1'e tasi */
static void merge_communities(int n, int community[MAX_NODES], int c1, int c2) // 2 adet Komunu (c1,c2) birlestirir. c2 yi c1 e tasir.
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

/* 0..k-1'e donustur */                              // donusturme islemi
static void relabel(int n, int community[MAX_NODES]) // Komunler birlestirilir ve tekrar isimlendirilir.
{
    int map[MAX_NODES];
    int i;
    for (i = 0; i < MAX_NODES; i++)
        map[i] = -1;
    int next = 0;
    for (i = 0; i < n; i++)
    {
        int c = community[i];
        if (map[c] == -1)
            map[c] = next++;
        community[i] = map[c];
    }
}

double common_neighbor_clustering(int n,
                                  int adj[MAX_NODES][MAX_NODES],
                                  int m,
                                  int degree[MAX_NODES],
                                  int community[MAX_NODES])
{
    int i, j;

    /* baslangicta her node kendi komununde */
    for (i = 0; i < n; i++)
        community[i] = i;

    double currentQ = compute_modularity(n, adj, m, degree, community);

    while (1)
    {
        int best_i = -1, best_j = -1;
        int best_score = 0;
        double best_deltaQ = 0.0;

        /* butun dugum ciftlerini  dene */
        for (i = 0; i < n; i++)
        {
            for (j = i + 1; j < n; j++)
            {
                if (community[i] == community[j])
                    continue;

                int score = common_neighbors(n, adj, i, j);
                if (score == 0)
                    continue;

                int temp_comm[MAX_NODES];
                for (int k = 0; k < n; k++)
                    temp_comm[k] = community[k];

                merge_communities(n, temp_comm, community[i], community[j]);

                double newQ = compute_modularity(n, adj, m, degree, temp_comm);
                double deltaQ = newQ - currentQ;

                if (score > best_score && deltaQ > 0.0)
                {
                    best_score = score;
                    best_i = i;
                    best_j = j;
                    best_deltaQ = deltaQ;
                }
            }
        }

        if (best_i == -1)
            break;

        merge_communities(n, community, community[best_i], community[best_j]);
        currentQ += best_deltaQ;
    }

    relabel(n, community);
    return currentQ;
}