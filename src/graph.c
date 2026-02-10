#include <stdio.h>
#include "graph.h"

int read_graph(const char *filename,
               int adj[MAX_NODES][MAX_NODES],
               int *n,
               int *m,
               int degree[MAX_NODES])
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("Dosya acilamadi");
        return 0;
    }

    int i, j;
    int max_index = -1;
    int edges = 0;

    for (i = 0; i < MAX_NODES; i++)
    {
        degree[i] = 0;
        for (j = 0; j < MAX_NODES; j++)
        {
            adj[i][j] = 0;
        }
    }

    while (fscanf(f, "%d %d", &i, &j) == 2)
    {
        if (i < 0 || i >= MAX_NODES || j < 0 || j >= MAX_NODES)
        {
            printf("Gecersiz kenar: %d %d\n", i, j);
            continue;
        }
        if (!adj[i][j])
        {
            adj[i][j] = 1;
            adj[j][i] = 1;
            degree[i]++;
            degree[j]++;
            edges++;
        }
        if (i > max_index)
            max_index = i;
        if (j > max_index)
            max_index = j;
    }

    fclose(f);

    *n = max_index + 1;
    *m = edges;

    return 1;
}

void print_adjacency_matrix(int n, int adj[MAX_NODES][MAX_NODES])
{
    int i, j;
    printf("Adjacency Matrix (n=%d):\n", n);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }
}

void print_communities(int n, int community[MAX_NODES])
{
    int i, j;
    int used[MAX_NODES];
    int used_count = 0;

    for (i = 0; i < MAX_NODES; i++)
        used[i] = -1;

    printf("Komunler:\n");

    for (i = 0; i < n; i++)
    {
        int c = community[i];
        int found = 0;

        /* Daha once yazildi mi kontrol et */
        for (j = 0; j < used_count; j++)
        {
            if (used[j] == c)
            {
                found = 1;
                break;
            }
        }

        if (!found)
        {
            used[used_count++] = c;
            printf("Komun %d: ", c + 1);

            for (j = 0; j < n; j++)
            {
                if (community[j] == c)
                {
                    printf("%d ", j + 1);
                }
            }
            printf("\n");
        }
    }
}