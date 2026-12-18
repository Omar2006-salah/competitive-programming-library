// Range DP: split the array into consecutive groups of size at most k
// dp[l][r][side] over a range plus a take/leave side, with a visited array so
// the memo is filled once per state.
// Source: Notion note "DP Ranges"

#include <bits/stdc++.h>
using namespace std;

const int N = 1005;

int dp[N][N][3];
bool vis[N][N][3];
vector<int> v;
int k;
int n;
int f(int l, int r, bool s)
{
    if(r - l + 1 > k) return -1e5;
    if (r == n)
    {
        return 0;
    }
    auto &soso = dp[l][r][s];
    if(vis[l][r][s])
    {
        return soso;
    }
    int gain = s ? -v[r] : v[r];
    vis[l][r][s] = 1;
    int c1 = -1e5, c2 = -1e5;
        c1 = f(l, r + 1, s) ;
        c2 = f(r + 1, r + 1, !s) ;
    return soso = max(c1, c2) + gain;
}
