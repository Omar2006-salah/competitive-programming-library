// Longest increasing subsequence, O(n^2) memoised version
// f(i) = length of the LIS ending at i, computed by trying every j < i with
// v[j] < v[i]. The note also keeps a vector of the sequences themselves for
// comparing candidates. (For the O(n log n) version, keep the smallest tail per
// length and lower_bound into it.)
// Complexity: O(n^2).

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
int n;
vector<int> v;
const int N = 205;
int dp[N];
bool vis[N];
int f(int i)
{
    if (i == n)
        return 0;
    auto &ret = dp[i];
    if (vis[i])
        return ret;
    vis[i] = 1;
    int max_ans = 0;
    for (int j = 0; j < i; j++)
    {
        if (v[j] < v[i])
            max_ans = max(max_ans, f(j));
    }
    return ret = 1 + max_ans;
}
vector<vector<int>> ans;
bool less_than(vector<int> &a, vector<int> &b)
{
    int n = min(a.size(), b.size());
    for (int i = 0; i < n; i++)
    {
        if (a[i] < b[i])
            return true;
        else if (a[i] > b[i])
            return false;
    }
    return a.size() < b.size();
}
void init()
{
    for (int k = 0; k < N; k++)
    {
        dp[k] = 1;
        vis[k] = 0;
    }
    cin >> n;
    v.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    ans.assign(n, vector<int>());
}
void build(int i)
{
    if (i == n)
        return;
    int max_ans = 0;
    int best_i = -1;
    for (int j = 0; j < i; j++)
    {
        if (v[j] < v[i])
        {
            if (f(j) > max_ans)
            {
                max_ans = f(j);
                best_i = j;
            }
            else if(f(j) == max_ans && best_i != -1 && less_than(ans[j], ans[best_i])){
                best_i = j;
            }
        }
    }
    if (best_i == -1)
    {
        ans[i].push_back(v[i]);
        return;
    }
    ans[i] = ans[best_i];
    ans[i].push_back(v[i]);
}
void solve()
{
    while (true)
    {
        init();
        if (!n)
            return;
        int max_ans = -1;
        int best_i = -1;
        for (int i = 0; i < n; i++)
        {
            f(i);
        }
        for (int i = 0; i < n; i++)
        {
            build(i);
        }

        for (int i = 0; i < n; i++)
        {
            if (f(i) > max_ans)
            {
                max_ans = f(i);
                best_i = i;
            }
            else if (f(i) == max_ans && best_i != -1 && less_than(ans[i], ans[best_i]))
            {
                best_i = i;
            }
        }
        cout << ans[best_i].size() << " ";
        for (auto x : ans[best_i])
        {
            cout << x << " ";
        }
        cout << ln;
    }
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
