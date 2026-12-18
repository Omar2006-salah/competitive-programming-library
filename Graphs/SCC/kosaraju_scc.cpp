// Kosaraju: strongly connected components
// First DFS pushes nodes by finish time, then the edges are reversed and a
// second DFS pops the stack, one component per pop.
// REVIEW: as written in the note the function counts nothing - `count` is never
// incremented and the second DFS does not label the component it visits, so it
// always returns 0. The traversal itself is correct; add the counter/labels.
// Complexity: O(n + m).
// Source: Notion note "Strongly Connected Component"

#include <bits/stdc++.h>
using namespace std;

int GenerateScc(int &n , vector<vector<int>> &adj){
    vector<int>vis(n+1,false);
    // make dfs and stack for finish
    stack<int>st;
    auto dfs = [&](auto && dfs , int root) -> void{
        vis[root] = true;
        for(auto &near : adj[root]){
            if(!vis[near]){
                dfs(dfs,near);
            }
        }
        st.push(root);
    };
    for(int i = 1; i<=n;i++){
        if(!vis[i]){
            dfs(dfs,i);
        }
    }
    // reverse edges
    vector<vector<int>>rev_adj(n+1);
    for(int i = 1; i<=n;i++){
        for(auto &it : adj[i]){
            rev_adj[it].push_back(i);
        }
    }
    // then make another dfs starting from st
    vis.assign(n+1,false);
    auto dfs2 = [&](auto && dfs2 , int root) -> void{
        vis[root] = true;
        for(auto &near : rev_adj[root]){
            if(!vis[near]){
                dfs2(dfs2,near);
            }
        }
    };
    int count = 0;
    while(!st.empty()){
        int node = st.top();
        st.pop();
        if(!vis[node]){
            dfs2(dfs2 , node);
        }
    }
    return count;
}
