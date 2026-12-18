// Kruskal minimum spanning tree
// Sort the edges by weight, then take an edge whenever its endpoints are in
// different DSU sets. A DFS at the end checks the tree really connects all
// nodes (the note's problem asks for -1 otherwise).
// This DSU is the corrected version of the one in the DSU+MST note: `sizes` is
// properly sized here.
// Complexity: O(m log m).
// Source: Notion note "Road Reparation" (CSES Road Reparation)

#define _CRT_SECURE_NO_WARNINGS
#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 7;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
struct dsu
{
    int n;
    vector<int> leaders, sizes;
    dsu(int sz)
    {
        n = sz;
        leaders = vector<int>(n + 1, 0);
        sizes = vector<int>(n + 1, 1);
        for (int i = 0; i <= n; i++)
        {
            leaders[i] = i;
        }
    }
    int get_leader(int node)
    {
        int dirct = leaders[node];
        if (dirct == node)
        {
            return node;
        }
        else
        {
            return leaders[node] = get_leader(dirct);
        }
    }
    bool same_group(int u, int v)
    {
        int r1 = get_leader(u);
        int r2 = get_leader(v);
        return r1 == r2;
    }
    bool merg(int u, int v)
    {
        int r1 = get_leader(u);
        int r2 = get_leader(v);
        if (r1 == r2)
            return 0;
        if (sizes[r1] > sizes[r2])
        {
            swap(r1, r2);
        }
        sizes[r2] += sizes[r1];
        leaders[r1] = r2;
        return 1;
    }
};
signed main()
{
    Omar_Salah;
    int n, m;
    cin >> n >> m;
    if (n == 1)
    {
        cout << "IMPOSSIBLE" << ln;
        return 0;
    }
    dsu ds(n);
    vector<tuple<int, int, int>> adj;
    vector<vector<int>> tree(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v, c;
        cin >> u >> v >> c;
        adj.push_back({c, u, v});
    }
    int sum = 0;
    sort(all(adj));
    int root = -1;
    vector<int> vis(n + 1, true);
    for (auto &[c, u, v] : adj)
    {
        if (ds.same_group(u, v))
            continue;
        sum += c;
        ds.merg(u, v);
        vis[u] = false;
        vis[v] = false;
        root = u;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    vis[0] = true;
    auto dfs = [&](auto &&dfs, int root) -> void
    {
        vis[root] = true;
        for (auto &near : tree[root])
        {
            if(!vis[near])
            dfs(dfs, near);
        }
    };
    if (root == -1)
    {
        cout << "IMPOSSIBLE" << ln;
        return 0;
    }
    dfs(dfs, root);
    if (find(all(vis), false) != vis.end())
    {
        cout << "IMPOSSIBLE" << ln;
        return 0;
    }
    // make dfs
    cout << sum << ln;
    return 0;
}
