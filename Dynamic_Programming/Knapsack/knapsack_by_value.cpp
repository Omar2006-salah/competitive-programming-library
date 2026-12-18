// Knapsack indexed by value instead of weight
// When the capacity is huge but the total value is small, dp[v] = minimum
// weight that achieves value v. Same take-or-leave, different dimension.
// Complexity: O(n * total value).
// Source: Notion note "Knapsack 2"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah             \
  ios::sync_with_stdio(false); \
  cin.tie(NULL);
const int MY_MOD = 1e9 + 7;
// ============ MAIN SOLUTION ============
const long long INF = 1e18;

void solve()
{
  int n;
  long long W;
  cin >> n >> W;

  vector<long long> ws(n), vs(n);
  long long total_sum = 0;

  for (int i = 0; i < n; i++)
  {
    cin >> ws[i] >> vs[i];
    total_sum += vs[i];
  }

  // dp[i][value]
  vector<vector<ll>> dp(n + 1, vector<ll>(total_sum + 1, 1e18));
  // dp[i][value] -->  dp[i][value] = min(dp[i + 1][value - v[i]] + weights[i] , dp[i + 1][value])
  // base case --> dp[n][0] = 0 , dp[n][any] = 1e18
  dp[n][0] = 0;
  for (int i = n - 1; i >= 0; i--)
  {
    for (int sum = 0; sum <= total_sum; sum++)
    {
      long long leave = dp[i + 1][sum];
      long long take = INF;

      if (sum >= vs[i])
        take = dp[i + 1][sum - vs[i]] + ws[i];

      dp[i][sum] = min(leave, take);
    }
  }
  long long ans = 0;

  for (int val = 0; val <= total_sum; val++)
  {
    if (dp[0][val] <= W)
      ans = val;
  }

  cout << ans;
}
int main()
{
  Omar_Salah;
  int t = 1;
  //cin >> t;
  while (t--)
  {
    solve();
  }

  return 0;
}
