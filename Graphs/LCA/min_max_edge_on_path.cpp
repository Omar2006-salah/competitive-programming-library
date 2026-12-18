// Binary lifting that also answers min/max edge weight on the path to an ancestor
// Alongside ancs[v][i] the note stores mx[v][i] and mn[v][i], the maximum and
// minimum edge on the 2^i-step jump, merged exactly like the ancestor table.
// get_info(node, k) then returns the min and max edge over k steps up.
// REVIEW: the note stores these as two lambdas that close over arrays declared
// elsewhere; the declarations here are mine. Combine with the LCA routine to
// get min/max edge on the path between two nodes.
// Complexity: O(n log n) build, O(log n) per query.
// Source: Notion note "Sparce Table with LCA trick"

#include <bits/stdc++.h>
using namespace std;
const int inf = (int)1e9;

vector<vector<pair<int,int>>> adj; // {to, weight}
const int MAXLOG = 20;
int ancs[100005][MAXLOG];
int mx[100005][MAXLOG];
int mn[100005][MAXLOG];
int lvl[100005];

void build_and_query() {
    const int log = MAXLOG - 1;

auto dfs = [&](auto &&dfs, int root, int parent , int wight) -> void
    {
        lvl[root] = lvl[parent] + 1;
        ancs[root][0] = parent;
        if (parent == 0)
        {
            mx[root][0] = -inf;
            mn[root][0] = inf;
        }
        else
        {
            mx[root][0] = mn[root][0] = wight;
        }
        for (int i = 1; i <= log; i++)
        {
            int p = ancs[root][i - 1];
            ancs[root][i] = ancs[p][i - 1];
            mx[root][i] = max(mx[root][i - 1], mx[p][i - 1]); // merge
            mn[root][i] = min(mn[root][i - 1], mn[p][i - 1]); // merge
        }
        for (auto &[near, cost] : adj[root])
        {
            if (near != parent)
            {
                dfs(dfs, near, root , cost);
            }
        }
    };

auto get_info = [&](int node, int k) -> pair<int, int>
    {
        int min_res = inf;
        int max_res = -inf;
        for (int bit = log; bit >= 0; bit--)
        {
            if ((1 << bit) & k)
            {
                max_res = max(max_res, mx[node][bit]);
                min_res = min(min_res, mn[node][bit]);
                node = ancs[node][bit];
            }
        }
        return {min_res, max_res};
    };

}
