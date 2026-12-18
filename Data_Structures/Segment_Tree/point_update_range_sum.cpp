// Segment Tree: point update + range sum query
// node/segment struct version. The tree is padded to a power of two, so every
// node covers a clean [lx, rx] range and the recursion never checks bounds
// against n. `merge` is the only thing that changes between sum/min/max/gcd.
// Complexity: O(n) build, O(log n) update and query, O(4n) memory.
// Source: Notion note "Segment Tree"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"
#define Omar_Salah ios::sync_with_stdio(false); cin.tie(NULL);
#define int long long

struct node
{
    int value;
    node()
    {
    }
    node(int v)
    {
        value = v;
    }
};
struct segment
{
    int sz;
    vector<node> tree;
    int defu;
    segment(vector<int> &arr , int def)
    {
        sz = 1;
        int n = arr.size();
        defu=def;
        while (sz <= n)
        {
            sz *= 2;
        }
        tree.assign(2*sz-1, node(defu));
        build(0, 0, sz - 1, arr);
    }
    node merge(const node &a, const node &b)
    {
        return node(a.value + b.value);
    }
    // x is index in array_tree
    void build(int x, int l, int r, vector<int> &arr)
    {
        if (l == r)
        {
            if (l < arr.size())
            {
                tree[x] = arr[l];
                return;
            }
            else{
                return;
            }
        }
        int mid = (l + r) / 2;
        // build left
        build(2 * x + 1, l, mid, arr);
        // build right
        build(2 * x + 2, mid + 1, r, arr);
        // merge
        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }
    // update point
    // assigne
    void update(int x, int lx, int lr, int target, int value)
    {
        if (lx == lr)
        {
            tree[x] = value;
            return;
        }
        int mid = (lx + lr) / 2;
        if (target <= mid)
        {
            update(2 * x + 1, lx, mid, target, value);
        }
        else
        {
            update(2 * x + 2, mid + 1, lr, target, value);
        }
        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }
    // query
    node query(int x, int lx, int rx, int l, int r)
    {
        // total inside
        if (lx >= l && rx <= r)
        {
            return tree[x];
        }
        // just out
        else if (l > rx || r < lx)
        {
            return node(defu); // defualt
        }
        else
        {
            int mid = (lx + rx) / 2;
            auto n1 = query(2 * x + 1, lx, mid, l, r);
            auto n2 = query(2 * x + 2, mid + 1, rx, l, r);
            return merge(n1, n2);
        }
    }
    void update(int idx,int value){
        update(0,0,sz-1,idx,value);
    }
    int get(int l,int r){
        return query(0,0,sz-1,l,r).value;
    }
};
void solve()
{
    int n,q; cin >> n>>q;
    vector<int>arr(n);
    for(auto &it : arr) cin >> it;
    segment tree(arr,0);
    while(q--){
        int t; cin >> t;
        if(t == 1){
            int idx,value; cin >> idx >> value;
            tree.update(idx,value);
        }
        else{
            int l,r; cin >>l>>r;
            r--;
            cout << tree.get(l,r) << ln;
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
    // read();
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
