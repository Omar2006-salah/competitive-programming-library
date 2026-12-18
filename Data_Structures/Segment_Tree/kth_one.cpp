// Segment Tree over a 0/1 array: find the k-th one
// The tree stores counts. To find the k-th one, descend: if the left child has
// at least k ones go left, otherwise go right with k - left_count.
// Point updates flip a position between 0 and 1.
// Complexity: O(log n) per update and per query.
// Source: Notion note "The K-one in Segment tree"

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
class SegmentTree
{
private:
    struct Node
    {
        int value;

        Node(int v = 0)
        {
            value = v;
        }
    };

    int size;
    vector<Node> tree;

private:
    Node merge(const Node &left, const Node &right)
    {
        return Node(left.value + right.value);
    }

    void update(int idx, int val, int x, int lx, int rx)
    {
        if (lx == rx)
        {
            tree[x] = Node(val);
            return;
        }

        int mid = (lx + rx) / 2;

        if (idx <= mid)
        {
            update(idx, val, 2 * x + 1, lx, mid);
        }
        else
        {
            update(idx, val, 2 * x + 2, mid + 1, rx);
        }

        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

    Node query(int l, int r, int x, int lx, int rx)
    {
        // no overlap
        if (lx > r || rx < l)
        {
            return Node();
        }

        // complete overlap
        if (lx >= l && rx <= r)
        {
            return tree[x];
        }

        int mid = (lx + rx) / 2;

        Node left = query(l, r, 2 * x + 1, lx, mid);
        Node right = query(l, r, 2 * x + 2, mid + 1, rx);

        return merge(left, right);
    }

    void build(vector<int> &arr, int x, int lx, int rx)
    {
        if (lx == rx)
        {
            if (lx < arr.size())
            {
                tree[x] = Node(arr[lx]);
            }
            return;
        }

        int mid = (lx + rx) / 2;

        build(arr, 2 * x + 1, lx, mid);
        build(arr, 2 * x + 2, mid + 1, rx);

        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }

public:
    SegmentTree(int n, vector<int> &arr)
    {
        size = 1;

        while (size < n)
        {
            size *= 2;
        }

        tree.assign(2 * size, Node());

        build(arr, 0, 0, size - 1);
    }

    void update(int idx, int val)
    {
        update(idx, val, 0, 0, size - 1);
    }

    int query(int l, int r)
    {
        return query(l, r, 0, 0, size - 1).value;
    }
};
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    SegmentTree seg(n, v);
    while (m--)
    {
        int t;
        cin >> t;
        if (t == 1)
        {
            int idx;
            cin >> idx;
            int get = seg.query(idx,idx);
            seg.update(idx, !get);
        }
        else
        {
            int k; cin >> k;
            auto f = [&](auto && f , int rem , int l , int r){
                if(l == r){
                    return l;
                }
                int mid = (l + r) / 2;
                int sum_left = seg.query(l , mid);
                int c1 = -1 , c2 = -1;
                if(sum_left >= rem){
                    c1 = f(f , rem , l , mid);
                }
                else{
                    c2 = f(f , rem - sum_left , mid + 1 , r);
                }
                return max(c1 , c2);
            };
            cout << f(f , k + 1 , 0 , n - 1) << ln;
        }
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
