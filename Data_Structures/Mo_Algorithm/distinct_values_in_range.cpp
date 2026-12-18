// Mo's Algorithm: number of distinct values in [l, r]
// Offline queries. Brute force answer per query but sort the queries by
// (block of l, r) so the two pointers move a total of O((n + q) sqrt n).
// add/remove must be O(1) each - here a frequency array plus a counter.
// Complexity: O((n + q) * sqrt(n)).
// Source: Notion note "Mo Algorithm"

#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define ln "\n"

const int N = 3e5 + 5, sq = ceil(sqrt(N));
const int Max_num = 1e6 + 5;
struct query
{
    int l, r, id, blk_id;
    query()
    {
    }
    query(int le, int re, int ide)
    {
        l = le;
        r = re;
        id = ide;
        blk_id = l / sq;
    }
};
void solve()
{
    int n;
    cin >> n;
    vector<int> arr(n);
    for (auto &it : arr)
        cin >> it;
    int q;
    cin >> q;
    vector<query> qs(q);
    vector<int> ans(q);
    for (int i = 0; i < q; i++)
    {
        int l, r;
        cin >> l >> r;
        l--;
        r--;
        qs[i] = query(l, r, i);
    }
    sort(all(qs), [&](const query &a, const query &b)
         {
        if(a.blk_id != b.blk_id){
            return a.blk_id < b.blk_id;
        }
        return a.r < b.r; });
    vector<int> vis(Max_num, 0);
    int res = 0;
    auto add = [&](int idx)
    {
        if (!vis[arr[idx]])
            res++;
        vis[arr[idx]]++;
    };
    auto rmv = [&](int idx)
    {
        vis[arr[idx]]--;
        if (!vis[arr[idx]])
            res--;
    };
    int p1 = 1, p2 = 0;
    auto mo = [&]()
    {
        for (int j = 0; j < q; j++)
        {
            int l = qs[j].l;
            int r = qs[j].r;
            int id = qs[j].id;
            while (p1 > l)
                add(--p1);
            while (p2 < r)
                add(++p2);
            while (p1 < l)
                rmv(p1++);
            while (p2 > r)
                rmv(p2--);
            ans[id] = res;
        }
    };
    mo();
    for (int i = 0; i < q; i++)
    {
        cout << ans[i] << ln;
    }
}
