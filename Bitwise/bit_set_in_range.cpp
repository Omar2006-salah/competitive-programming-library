// Does any number in [L, R] have bit b set? (digit DP over the bits)
// The note builds the answer by walking the bits from the most significant one,
// tracking whether the prefix is still equal to the bound, which is the digit DP
// pattern applied to binary digits instead of decimal ones.
// Source: Notion note "Bits and Tricks"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define fast                     \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 7;
const int inf = 1e18;
const int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1}, dy[8] = {0, 1, 0, -1, -1, 1, -1, 1};
// ============ MAIN SOLUTION ============
int dp[32][2][2];
int k;
int target_bit;
int f(int i, int t, int seen)
{
    // basecase
    if (i == -1)
    {
        return seen;
    }
    auto &ret = dp[i][t][seen];
    if (~ret)
        return ret;
    ret = 0;
    int up = t ? ((1 << i) & k) > 0 : 1;
    for (int d = 0; d <= up; d++)
    {
        int new_t = t && (d == up);
        if (i == target_bit)
        {
            ret += f(i - 1, new_t, seen || d);
        }
        else
        {
            ret += f(i - 1, new_t, seen);
        }
    }
    return ret;
}
void solve()
{
    int a, b, l, r;
    cin >> a >> b >> l >> r;
    for (int bit = 0; bit < 31; bit++)
    {
        int p1 = ((1 << bit) & a) > 0;
        int p2 = ((1 << bit) & b) > 0;
        if (p1 < p2)
        {
            cout << "NO" << ln;
            return;
        }
    }
    for (int bit = 0; bit < 31; bit++)
    {
        int p1 = ((1 << bit) & a) > 0;
        int p2 = ((1 << bit) & b) > 0;
        if (p1 == p2)
            continue;
        // is the bit --> bit on in any number from range L --> Range R
        memset(dp, -1, sizeof dp);
        k = r;
        target_bit = bit;
        int cnt_r = f(31, 1, 0);
        memset(dp, -1, sizeof dp);
        k = l - 1;
        target_bit = bit;
        int cnt_l = f(31, 1, 0);
        if (cnt_r == cnt_l)
        {
            cout << "NO" << ln;
            return;
        }
    }
    cout << "YES" << ln;
    return;
}
void read()
{
    freopen("Files/in.txt", "r", stdin);
    freopen("Files/out.txt", "w", stdout);
}
signed main()
{
    fast;
    // read();
    int t = 1;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
