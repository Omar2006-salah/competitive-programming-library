// Disjoint Set Union: simple version (no size heuristic, no compression)
// Merges by making the smaller leader the parent of the bigger one, which keeps
// the naive tree shallow in practice but gives no guarantee.
// Complexity: O(n) worst case per find without path compression.
// Source: Notion note "DSU And MST"

#include <bits/stdc++.h>
using namespace std;

struct dsu

{

    int n;
    vector<int> leaders;
    dsu(int sz)

    {
        n = sz;
        leaders = vector<int>(n + 1, 0);
        for (int i = 0; i <= n; i++)

        {
            leaders[i] = i;
        }
    }
    int get_leader(int node){
        int dirct = leaders[node];
        if(dirct == node){
            return node;
        }
        else{
            return get_leader(dirct);
        }
    }
    bool merg(int u, int v)

    {
        int leader_x = get_leader(u);
        int leader_y = get_leader(v);
        if (leader_x == leader_y)
            return 0;
        if(leader_x < leader_y){
            leaders[leader_y] = leader_x;
        }
        else{
            leaders[leader_x] = leader_y;
        }
        return 1;
    }
};
