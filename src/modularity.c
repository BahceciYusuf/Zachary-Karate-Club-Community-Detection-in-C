#include "modularity.h"

double compute_modularity(int n,
                          int adj[MAX_NODES][MAX_NODES],
                          int m,
                          int degree[MAX_NODES],
                          int community[MAX_NODES])
{
    double two_m = 2.0 * m;
    double Q = 0.0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (community[i] == community[j])
            {
                double Aij = adj[i][j];
                double expected = (degree[i] * degree[j]) / two_m;
                Q += (Aij - expected);
            }
        }
    }

    Q /= two_m;
    return Q;
}