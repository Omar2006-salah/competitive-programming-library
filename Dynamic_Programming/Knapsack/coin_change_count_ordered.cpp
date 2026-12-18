// Coin change: count the ordered ways to reach a target (permutations count)
// Memoised recursion over the remaining sum; at each state every coin is tried,
// so 1+2 and 2+1 are counted separately.
// Complexity: O(target * coins) states.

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
int n, x;
vector<int> v;
int dp[1000001];
int rec(int sum)
{
    if (dp[sum] != -1)
    {
        return dp[sum];
    }

    if (sum == x)
    {
        return 1;
    }
    if ( sum > x)
    {
        return 0;
    }
    int ans = 0;
    for(int j = 0; j < n; j++)
    {
        if (sum + v[j] <= x)
        {
            ans = (ans + rec(sum + v[j])) % MY_MOD;
        }
    }
    return dp[sum] = ans;
}
void solve()
{
    cin >> n >> x;
    v = vector<int>(n);
    memset(dp, -1, sizeof(dp));
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    cout << rec(0) << ln;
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
