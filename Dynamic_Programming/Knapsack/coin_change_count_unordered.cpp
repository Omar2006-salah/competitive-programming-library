// Coin change: count the ways to make a sum, order not counted (combinations)
// The coin loop is outside and the sum loop inside, so each multiset is counted
// once. The difference from the ordered version is only the loop order.
// REVIEW: the note's version adds without taking the modulo after the addition
// (`dp[sum] += dp[sum - v[i]] % MOD`), so the value can overflow for large
// targets. Wrap the whole addition in a modulo if you use it as-is.
// Complexity: O(sum * coins).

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
void solve()
{
    int n, x;
    cin >> n >> x;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    vector<int> dp(x + 1);
    dp[0] = 1; // base case
    for (int i = 0; i < n; i++)
    {
        // Option Take it
        for (int sum = v[i]; sum <= x; sum++)
        {
            dp[sum] += (dp[sum - v[i]] % MY_MOD);
        }
    }
    cout << dp[x] << ln;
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
