// DP that stores whole strings (all paths), not just counts
// dp[i][j] holds the list of paths reaching that cell, so the answer is
// materialised directly instead of being rebuilt at the end.
// Source: Notion note "Dynamic Programming (Basics)"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"

vector<vector<string> > dp;
vector<vector<bool>> vis;
string a, b;
string rec(int i, int j) {
    if (i > a.length() || j > b.length()) {
        vis[i][j] = true;
        return "";
    }
    if (vis[i][j]) {
        return dp[i][j];
    }
    if (a[i - 1] == b[j - 1]) {
        auto res = rec(i + 1, j + 1);
        res.push_back(a[i-1]);
        vis[i][j] = true;
        return dp[i][j] = res;
    } else {
        auto s1 = rec(i, j + 1);
        auto s2 = rec(i + 1, j);
        vis[i][j] = true;
        if (s1.length() > s2.length()) {
            return dp[i][j] = s1;
        } else {
            return dp[i][j] = s2;
        }
    }
}
void solve() {
    cin >> a >> b;
    if (a.length() > b.length()) {
        swap(a, b);
    }
    dp = vector<vector<string> >(a.length() + 2, vector<string>(b.length() + 2));
    vis = vector<vector<bool> >(a.length() + 2, vector<bool>(b.length() + 2 , false));
    auto res = rec(1, 1);
    reverse(res.begin(), res.end());
    cout << res << ln;
}
