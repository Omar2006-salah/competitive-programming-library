// Articulation points (cut vertices) with tin/low
// tin = entry time in the DFS, low = smallest tin reachable from the subtree.
// A non-root v is an articulation point when low[child] >= tin[v]; the root is
// one when it has more than one DFS child.
// Complexity: O(n + m).
// Source: Notion note "Cut Points && Bridges Algorithm"

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
int timer;
vector<int> tin;
vector<int> low;
vector<bool> art_point;
vector<bool> vis;
void init()
{
    cin >> n >> m;
    adj = vector<vector<int>>(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    timer = 0;
    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
    art_point.assign(n + 1, false);
    vis.assign(n + 1, false);
}
void dfs(int root, int parent)
{
    vis[root] = true;
    tin[root] = timer++;
    low[root] = tin[root];
    int childs = 0;
    for (auto &near : adj[root])
    {
        if (near == parent)
            continue;
        if (vis[near])
        {
            low[root] = min(low[root], tin[near]);
        }
        else
        {
            childs++;
            dfs(near, root);
            low[root] = min(low[root], low[near]);
            if (parent != -1 && low[near] >= tin[root])
            art_point[root] = true;
        }
            }
    if(parent == -1 && childs > 1){
        art_point[root] = true;
    }
}
