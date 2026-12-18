// 0/1 knapsack with memoisation on the remaining capacity
// take-or-leave per item; the memo key is only the remaining weight, because
// that is the only thing the future depends on. Note's own solution to the
// classic knapsack problem.
// Complexity: O(n * capacity).
// Source: Notion note "Normal Knapsack"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MY_MOD = 1e9 + 7;
// ============ MAIN SOLUTION ============
struct day
{
    ll a, b, c;
};
int n, w;
int wss[101], vs[101];
ll dp[101][100001];
ll rec(int i, int rem)
{
    if (rem < 0)
    {
        return -1e18;
    }

    if (i == n)
        return 0;

    if (dp[i][rem] != -1)
    {
        return dp[i][rem];
    }
    ll ans = -1e18;
    ans = max(ans, rec(i + 1, rem));

    ans = max(ans, vs[i] + rec(i + 1, rem - wss[i]));

    return dp[i][rem] = ans;
}
void solve()
{
    for (int i = 0; i < 101; i++)
    {
        for (int j = 0; j < 100001; j++)
        {
            dp[i][j] = -1;
        }
    }
    cin >> n >> w;
    for (int i = 0; i < n; i++)
    {
        cin >> wss[i] >> vs[i];
    }
    cout << rec(0, w);
}
int main()
{
    Omar_Salah;
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
