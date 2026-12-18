// Bellman-Ford: detect whether a negative cycle exists anywhere in the graph
// Initialises every distance to 0 instead of one source, so the relaxation
// works from all components at once; any edge still relaxable after n-1 rounds
// means a negative cycle exists.
// Complexity: O(n * m) time, O(n) memory.
// Source: Notion note "Bellman Ford"

#include <bits/stdc++.h>
using namespace std;

bool hasNegativeCycle(int n, vector<tuple<int,int,int>>& edges)
{
    vector<long long> dist(n + 1, 0);

    for(int i = 1; i <= n - 1; i++)
    {
        for(auto [u,v,w] : edges)
        {
            if(dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
            }
        }
    }

    for(auto [u,v,w] : edges)
    {
        if(dist[u] + w < dist[v])
        {
            return true;
        }
    }

    return false;
}
