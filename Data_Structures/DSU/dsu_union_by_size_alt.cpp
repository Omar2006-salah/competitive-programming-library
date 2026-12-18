// Disjoint Set Union: alternative union-by-size version from the DSU+MST note
// REVIEW: as written in the note this version has two defects that I did not
// silently patch: (1) `sizes` is never resized, so sizes[i] writes out of
// bounds; (2) the size comparison uses sizes[u]/sizes[v] (the two input nodes)
// instead of sizes[leader_x]/sizes[leader_y] (the two sets), and then attaches
// leaders[leader_x] = leader_y regardless of the swap. Use
// dsu_union_by_size_path_compression.cpp unless you fix these.
// Source: Notion note "DSU And MST"

#include <bits/stdc++.h>
using namespace std;

struct dsu

{
    int n;
    vector<int> leaders, sizes;
    dsu(int sz)

    {
        n = sz;
        leaders = vector<int>(n + 1, 0);
        for (int i = 0; i <= n; i++)
        {
            leaders[i] = i;
            sizes[i] = 1;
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
    bool merg(int u, int v)
    {
        int leader_x = get_leader(u);
        int leader_y = get_leader(v);
        if (leader_x == leader_y)
            return 0;
        if (sizes[u] > sizes[v])
        {
            swap(u, v);
        }
        sizes[v] += sizes[u];
        leaders[leader_x] = leader_y;
        return 1;
    }
};
