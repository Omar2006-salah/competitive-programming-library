// Range DP worked example from the note, written as a full program
// The note's second style: choose a split point inside the range and combine
// the two halves.
// Source: Notion note "DP Ranges"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
#define read                          \
    freopen("input.txt", "r", stdin); \
    freopen("output.txt", "w", stdout);
const int MOD = 1e9 + 7;
const ll inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
void solve()
{
    int n;
    cin >> n;
    vector<ll> v(n);
    vector<ll> pre(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
        if (i == 0)
        {
            pre[i] = v[i];
        }
        else
        {
            pre[i] = v[i] + pre[i - 1];
        }
    }
    vector<vector<ll>> dp(n + 2, vector<ll>(n + 2));
    vector<vector<int>> vis(n + 2, vector<int>(n + 2, 0));
    function<ll(int, int)> f = [&](int l, int r) -> ll
    {
        if (r == n || l >= r)
            return 0;
        auto &ret = dp[l][r];
        if (vis[l][r])
            return ret;
        vis[l][r] = 1;
        ll ans = 1e18;
        for(int k = l; k < r; k++){
            ans = min(ans , f(l , k) + f(k + 1 , r));
        }
       return  ret = ans + pre[r] - (l?pre[l - 1] : 0);
    };
    cout << f(0 , n - 1) << ln;
}
int main()
{
    Omar_Salah;
    // read
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
