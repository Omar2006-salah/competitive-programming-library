// Sparse table: range minimum query, O(1) per query after O(n log n) build
// st[i][k] holds the minimum over 2^k elements starting at i; a query merges
// the two overlapping blocks of length 2^floor(log2(len)).
// Source: Notion note "RMQ"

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
// ============ MAIN SOLUTION ============
// Sparce Table Start here
const int N = 2e5 + 5;
ll LOG[N];
void pre_count()
{
    LOG[1] = 0;
    for (int i = 2; i < N; i++)
    {
        LOG[i] = LOG[i >> 1] + 1;
    }
}
int merge(int a, int b)
{
    return min(a, b);
}
vector<vector<int>> buildSp(const vector<int> &nums)
{
    pre_count();
    int n = nums.size();
    int maxLog = __lg(n) + 1;

    vector<vector<int>> SP(maxLog, vector<int>(n));
    SP[0] = nums;

    for (int bit = 1; bit < maxLog; bit++)
    {
        for (int i = 0; i + (1 << bit) <= n; i++)
        {
            SP[bit][i] = merge(
                SP[bit - 1][i],
                SP[bit - 1][i + (1 << (bit - 1))]
            );
        }
    }

    return SP;
}
// Sparce Table Ends Here And Start Querying
int query(int l, int r, vector<vector<int>> &sp)
{
    int pw = LOG[r - l + 1];
    return merge(sp[pw][l], sp[pw][r - (1ll << pw) + 1]);
}
void solve()
{
    int n , q; cin >> n >> q;
    vector<int> nums(n);
    for(int i = 0; i < n; i++) cin >> nums[i];
    auto Sp = buildSp(nums);
    while(q--){
        int l , r; cin >> l >> r;
        l--;
        r--;
        cout << query(l , r , Sp) << ln;
    }
}
int main()
{
    Omar_Salah;
    //read 
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
