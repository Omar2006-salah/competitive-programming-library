// Floyd-Warshall: all pairs shortest paths
// dist[i][j] through an intermediate vertex k, for every k in order. Works with
// negative edges and detects a negative cycle when dist[i][i] < 0.
// Complexity: O(n^3) time, O(n^2) memory.
// Source: Notion note "Floyd Warshall Algorithm"

#include <bits/stdc++.h>
using namespace std;
const int inf = (int)1e9;

int n, m;
const int N = 505;
int dis[N][N];
void solve()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            dis[i][j] = inf;
        }
    }
    // direct
    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        dis[u][v] = w;
    }
    for (int node = 1; node <= n; node++)
    {
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                if(dis[i][j] > dis[i][node] + dis[node][j]){
                    dis[i][j] = dis[i][node] + dis[node][j];
                }
            }
        }
    }
}
