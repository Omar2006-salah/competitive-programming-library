// Bridges with tin/low
// An edge (v, child) is a bridge exactly when low[child] > tin[v]: nothing in
// the child's subtree can reach v or anything above it without that edge.
// Complexity: O(n + m).
// Source: Notion note "Cut Points && Bridges Algorithm"

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
int timer;
vector<int> tin;
vector<int> low;
set<pair<int,int>>st;
vector<bool> vis;
void init()
{
    adj = vector<vector<int>>(n + 1);
    timer = 0;
    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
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
            if (low[near] > tin[root]){
                st.insert({min(near,root) , max(near,root)});
            }
        }
    }
}
