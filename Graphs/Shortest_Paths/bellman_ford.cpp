// Bellman-Ford: single source shortest paths with negative edges
// Relaxes every edge n-1 times (a shortest path has at most n-1 edges), then
// does one more pass: if any edge can still be relaxed there is a negative
// cycle reachable from src, and that is reported through `cycle`.
// Complexity: O(n * m) time, O(n) memory.
// Source: Notion note "Bellman Ford"

#include <bits/stdc++.h>
using namespace std;

vector<int> Bellman_Ford(int n,

                         vector<tuple<int, int, int>> edges,

                         int src,

                         bool &cycle)

{

    vector<int> dis(n + 1, 1e9);
    dis[src] = 0;
    for (int i = 1; i <= n - 1; i++)

    {
        for (auto [u, v, w] : edges)

        {
            if (dis[u] != 1e9 &&
                dis[u] + w < dis[v])

            {
                dis[v] = dis[u] + w;
            }
        }
    }
    cycle = false;
    for (auto [u, v, w] : edges)

    {

        if (dis[u] != 1e9 &&

            dis[u] + w < dis[v])

        {

            cycle = true;
            break;
        }
    }

    return dis;

}
