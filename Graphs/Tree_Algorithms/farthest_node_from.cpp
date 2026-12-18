// Farthest node from a start node (one DFS pass, recursive)
// The lambda returns {farthest node, distance} for its subtree and keeps the
// child that reaches deepest.
// REVIEW: the note's snippet stops before the lambda's closing brace and has no
// return statement; the missing `return res;` and closing `};` are supplied here
// so the file compiles. This is one pass of the two-pass tree-diameter trick -
// run it from any node, then run it again from the node it returns to get the
// diameter.
// Complexity: O(n).
// Source: Notion note "Tree && Graph Tricks"

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj; // tree adjacency

void solve_diameter() {

function<pair<int,int>(int, int, int)> dfs =
[&](int node, int par, int dis) -> pair<int,int> {

    pair<int,int> res = {node, dis};

    for (auto near : adj[node]) {
        if (near == par) continue;

        auto res2 = dfs(near, node, dis + 1);

        if (res2.second > res.second) {
            res = res2;
        }
    }

    return res;
};
}
