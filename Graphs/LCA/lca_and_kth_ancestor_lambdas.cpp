// LCA + k-th ancestor as lambdas (binary lifting)
// get_k walks the set bits of k up the ancestor table; lca levels the two nodes
// first, then jumps both while their 2^i ancestors differ.
// The note stores these as lambdas inside main, so the arrays and `log` are
// declared here to make the file stand alone.
// Complexity: O(log n) per query.
// Source: Notion note "LCA and Binary Lifting"

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
const int MAXLOG = 20;
int ancs[100005][20];
int lvl[100005];
const int log_ = MAXLOG;

void queries() {
    const int log = MAXLOG;

    auto dfs = [&](auto &&dfs,int root , int parent) -> void {
        lvl[root]=lvl[parent]+1;
        ancs[root][0]=parent;
        for(int i = 1; i<log;i++){
            int p = ancs[root][i-1];
            ancs[root][i]=ancs[p][i-1];
        }
        for(auto &near : adj[root]){
            if(near != parent){
                dfs(dfs,near,root);
            }
        }
    };
    dfs(dfs,1,0);
    auto get_k = [&](int node , int k){
        for(int i =log-1;i>=0;i--){
            if((1<<i)&k){
                node=ancs[node][i];
            }
        }
        return node;
    };
    auto lca = [&](int u,int v){
        if(lvl[u]>lvl[v])swap(u,v);
        v = get_k(v,lvl[v]-lvl[u]);
        if(u == v)return u;
        // same level
        for(int i = log-1;i>=0;i--){
            if(ancs[u][i] != ancs[v][i]){
                u = ancs[u][i];
                v = ancs[v][i];
            }
        }
        return ancs[u][0]; // under the lca direct
    };

}
