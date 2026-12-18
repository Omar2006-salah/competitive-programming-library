// Dynamic (sparse) Segment Tree: point add + range sum over a huge coordinate range
// Nodes are created only along the paths that are actually touched, so the
// domain can be [-2e15, 2e15] while memory stays O(q log C).
// A missing child (-1) reads as 0.
// Complexity: O(log C) per update and query, C = coordinate range size.
// Source: Notion note "Dynamic Segment tree"

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define ll long long
struct Node {
    int val = 0;
    int lc = -1;
    int rc = -1;
};
struct DynamicSegTree {
    static constexpr ll L = -2000000000000000LL;
    static constexpr ll R =  2000000000000000LL;

    vector<Node> tree;
    DynamicSegTree() {
        tree.reserve(12000000);
        tree.push_back(Node());
    }

private:

    inline void make_left(int node) {
        if (tree[node].lc == -1) {
            tree[node].lc = tree.size();
            tree.push_back(Node());
        }
    }

    inline void make_right(int node) {
        if (tree[node].rc == -1) {
            tree[node].rc = tree.size();
            tree.push_back(Node());
        }
    }

    inline int get_value(int node) {
        return node == -1 ? 0 : tree[node].val;
    }

    inline void merge(int node) {
        tree[node].val =
            get_value(tree[node].lc) +
            get_value(tree[node].rc);
    }

    void update(int node, ll l, ll r, ll pos, int value) {

        if (l == r) {
            tree[node].val += value;
            return;
        }

        ll mid = l + (r - l) / 2;

        if (pos <= mid) {
            make_left(node);

            update(
                tree[node].lc,
                l,
                mid,
                pos,
                value
            );
        }
        else {
            make_right(node);

            update(
                tree[node].rc,
                mid + 1,
                r,
                pos,
                value
            );
        }

        merge(node);
    }

    int query(int node, ll l, ll r, ll ql, ll qr) {

        if (node == -1 || qr < l || r < ql)
            return 0;

        if (ql <= l && r <= qr)
            return tree[node].val;

        ll mid = l + (r - l) / 2;

        return query(
            tree[node].lc,
            l,
            mid,
            ql,
            qr
        )
        +
        query(
            tree[node].rc,
            mid + 1,
            r,
            ql,
            qr
        );
    }

public:

    void update(ll pos, int value) {
        update(0, L, R, pos, value);
    }

    int query(ll l, ll r) {
        return query(0, L, R, l, r);
    }
};
