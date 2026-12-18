// Depth (number of levels) of a tree from any node
// Plain DFS carrying the parent so the walk does not go back up; the deepest
// level reached is the tree's height.
// Complexity: O(n).
// Source: Notion note "Tree && Graph Tricks"

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj; // tree adjacency

int dfs(int node, int parent)
{
    int d = 1;
    for (auto &ch : adj[node])
    {
        if (ch == parent)
            continue;
        d = max(d, 1 + dfs(ch, node));
    }

    return d;
}
