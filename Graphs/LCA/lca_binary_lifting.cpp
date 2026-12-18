// LCA with binary lifting (complete version from the note)
// ancs[v][i] is the 2^i-th ancestor of v; lifting the deeper node to the same
// level and then both nodes together finds the lowest common ancestor in
// O(log n).
// Complexity: O(n log n) build, O(log n) per query.
// Source: Notion note "Lowest Common Ancestor (LCA)"

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj; // tree adjacency, 1-indexed

const int N = 1e5 + 5;
const int LOG = 20;
vector<vector<int>> up; // dsa up for tree
vector<int> dis;
int timer = 0;
vector<int> tin, tout;
void dfs(int node, int parent)
{
    tin[node] = ++timer;
    up[node][0] = parent;
    for (int j = 1; j < LOG; j++)
    {

        up[node][j] = up[up[node][j - 1]][j - 1]; // please under stand it
    }
    for (auto &ch : adj[node])
    {
        if (ch == parent)
            continue;
        dis[ch] = dis[node] + 1;
        dfs(ch, node);
    }
    tout[node] = ++timer;
}
bool is_ancestor(int u, int v)
{
    // as  u is ancestor so we go in u firsr and go out from u secound
    // so time in for u is less or equal and time out from u is bigger or equal
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}
int lca(int u, int v)
{
    if (is_ancestor(u, v))
    {
        return u;
    }
    else if (is_ancestor(v, u))
    {
        return v;
    }
    else
    {
        for(int i = LOG - 1; i >= 0; i--){
            if(!is_ancestor(up[u][i] , v)){
                u = up[u][i];
            }
        }
        return up[u][0];
    }
}
void pre_for_lca(int root , int n){
    tin = vector<int>(n + 1);
    tout = vector<int>(n + 1);
    dis = vector<int>(n + 1 , 0);
    up = vector<vector<int>>(n + 1 , vector<int>(LOG));
    dfs(root , root);
}
