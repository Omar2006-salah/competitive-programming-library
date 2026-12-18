// Sqrt Decomposition with Lazy: range add, range assign, range sum
// Each block keeps its sum plus two lazy tags. Assign and add interact: an
// assign overrides any pending add, and an add on a block that is already
// waiting to be assigned just moves the assigned value instead of adding a tag.
// Tags are pushed down before touching single elements.
// Complexity: O(sqrt n) per operation.
// Source: Notion note "Lazy Sqrt"

#define _CRT_SECURE_NO_WARNINGS
#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 7;
const int inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
const int N = 2e6 + 5, SQ = ceil(sqrt(N));
struct block
{
    bool is_lazy_sum = 0, is_lazy_assigne = 0;
    int sum = 0;
    int lazy_sum = 0, lazy_assigne = 0;
};
void solve()
{
    int n, q;
    cin >> n >> q;
    vector<int> arr(n);
    vector<block> blocks(SQ);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
        blocks[i / SQ].sum += arr[i];
    }
    auto push = [&](int id)
    {
        if (!blocks[id].is_lazy_sum && !blocks[id].is_lazy_assigne)
            return;
        int left = id * SQ;
        int right = min(n - 1, left + SQ - 1);
        if (blocks[id].is_lazy_assigne)
        {
            for (int j = left; j <= right; j++)
            {
                arr[j] = blocks[id].lazy_assigne;
            }
            blocks[id].is_lazy_assigne = 0;
            blocks[id].lazy_assigne = 0;
        }
        if (blocks[id].is_lazy_sum)
        {
            for (int j = left; j <= right; j++)
            {
                arr[j] += blocks[id].lazy_sum;
            }
            blocks[id].is_lazy_sum = 0;
            blocks[id].lazy_sum = 0;
        }
    };
    auto update_add = [&](int l, int r, int x)
    {
        while (l % SQ && l <= r)
        {
            push(l / SQ);
            arr[l] += x;
            blocks[l/SQ].sum += x;
            l++;
        }
        while (l + SQ - 1 <= r)
        {
            int left = (l / SQ) * SQ;
            int right = min(n - 1, left + SQ - 1);
            int sz = right - left + 1;
            if (blocks[l / SQ].is_lazy_assigne)
            {
                blocks[l / SQ].lazy_assigne += x;
                blocks[l / SQ].sum += (sz * x);
            }
            else
            {
                blocks[l / SQ].is_lazy_sum = true;
                blocks[l / SQ].lazy_sum += x;
                blocks[l / SQ].sum += (sz * x);
            }
            l += SQ;
        }
        while (l <= r)
        {
            push(l / SQ);
            arr[l] += x;
            blocks[l/SQ].sum += x;
            l++;
        }
    };
    auto update_ass = [&](int l, int r, int x)
    {
        while (l % SQ && l <= r)
        {
            push(l / SQ);
            blocks[l/SQ].sum += x - arr[l];
            arr[l] = x;
            l++;
        }
        while (l + SQ - 1 <= r)
        {
            int left = (l / SQ) * SQ;
            int right = min(n - 1, left + SQ - 1);
            int sz = right - left + 1;
            if (blocks[l / SQ].is_lazy_assigne)
            {
                blocks[l / SQ].lazy_assigne = x;
                blocks[l / SQ].sum = (sz * x);
                blocks[l/SQ].is_lazy_sum = false;
                blocks[l/SQ].lazy_sum = 0;
            }
            else
            {
                blocks[l / SQ].is_lazy_sum = false;
                blocks[l / SQ].lazy_sum  = 0;
                blocks[l / SQ].sum = (sz * x);
                blocks[l/SQ].is_lazy_assigne = true;
                blocks[l/SQ].lazy_assigne = x;
            }
            l += SQ;
        }
        while (l <= r)
        {
            push(l / SQ);
            blocks[l/SQ].sum += x - arr[l];
            arr[l] = x;
            l++;
        }
    };
    auto query = [&](int l , int r){
        int x = 0;
        while (l % SQ && l <= r)
        {
            push(l / SQ);
            x+=arr[l];
            l++;
        }
        while (l + SQ - 1 <= r)
        {
            x += blocks[l/SQ].sum;
            l += SQ;
        }
        while (l <= r)
        {
            push(l / SQ);
            x += arr[l];
            l++;
        }
        return x;
    };
    while(q--){
        int t; cin >> t;
        if(t == 1){
            int l , r , x; cin >> l >> r >> x;
            l--;
            r--;
            update_add(l,r,x);
        }
        else if(t == 2){
            int l , r , x; cin >> l >> r >> x;
            l--;
            r--;
            update_ass(l,r,x);
        }
        else{
            int l , r; cin >> l >> r;
            l--;
            r--;
            cout << query(l,r) << ln;
        }
    }
}
void read()
{
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}
signed main()
{
    Omar_Salah;
    read();
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
