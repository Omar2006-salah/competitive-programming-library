// Bitmask DP worked example from the note (knowBit + subset states)
// A bitmask holds which elements are already used, so the state is
// (mask, last) and the transition adds one unused element.
// Complexity: O(2^n * n) states.
// Source: Notion note "DP Masks & Digits"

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
bool knowBit(int n, int i) { return (n >> i) & 1; }
void setBit(int &n, int i)
{
    n |= (1 << i);
}
void resetBit(int &n, int i)
{
    n &= ~(1 << i);
}
void flipBit(int &n, int i) { n ^= (1 << i); }
int n;
const int N = 22;
int dis[N][N];
ll dp[N][(1 << N)]; // index , mask represented (visited or not ex: 0101001)
ll f(int node, int mask)
{
    // base case
    if (__builtin_popcountll(mask) == n)
    {
        return 0;
    }
    auto &ret = dp[node][mask];
    if (~ret)
        return ret;
    // first visit this node -->
    ret = 0;
    // visit all edges if not visit them
    ll ans = 1e18;
    for (int i = 0; i < n; i++)
    {
        if (knowBit(mask, i))
            continue; // it is already visited
        ans = min(ans, dis[node][i] + f(i, (mask | (1 << i))));
    }
    return ret = ans;
}
void init()
{
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> dis[i][j]; // distance to go from node i --> node j
        }
    }
    memset(dp, -1, sizeof dp);
}
void solve()
{
    init();
    cout << f(0, 0) << ln;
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
