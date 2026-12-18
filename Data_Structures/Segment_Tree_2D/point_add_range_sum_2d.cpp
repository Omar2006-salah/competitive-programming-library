// 2D Segment Tree (segment tree of segment trees): point update + rectangle sum
// Each x-node owns a full segment tree over the y dimension. Building a node
// merges its two children row by row; an update walks the x path and repairs
// the y tree along it.
// Complexity: O(n*m) build, O(log n * log m) update and query, O(16*n*m) memory.
// Source: Notion note "2D Segment Tree"

#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum;
    Node() { sum = 0; }
    Node(int x) { sum = x; }
};
class SegTree2D {
private:
    int n, m;
    vector<vector<int>> arr;
    vector<vector<Node>> tree;

    Node merg(const Node &a, const Node &b) {
        return Node(a.sum + b.sum);
    }

    void update_merg_y(int node_x, int node_y, int ly, int ry, int y) {
        tree[node_x][node_y] = merg(tree[node_x * 2 + 1][node_y], tree[node_x * 2 + 2][node_y]);
        if (ly == ry) return;

        int mid = (ly + ry) / 2;
        if (y <= mid)
            update_merg_y(node_x, node_y * 2 + 1, ly, mid, y);
        else
            update_merg_y(node_x, node_y * 2 + 2, mid + 1, ry, y);
    }

    void merg_y(int node_x, int node_y, int ly, int ry) {
        if (ly == ry) {
            tree[node_x][node_y] = merg(tree[node_x * 2 + 1][node_y], tree[node_x * 2 + 2][node_y]);
            return;
        }
        int mid = (ly + ry) / 2;
        merg_y(node_x, node_y * 2 + 1, ly, mid);
        merg_y(node_x, node_y * 2 + 2, mid + 1, ry);
        tree[node_x][node_y] = merg(tree[node_x][node_y * 2 + 1], tree[node_x][node_y * 2 + 2]);
    }

public:
    SegTree2D(vector<vector<int>>& a) {
        n = a.size();
        m = a[0].size();
        arr = a;
        tree.resize(4 * n, vector<Node>(4 * m));
        build_x(0, 0, n - 1);
    }

    int query(int x1, int y1, int x2, int y2) {
        return query_x(0, 0, n - 1, x1, x2, y1, y2).sum;
    }

    void update(int x, int y, int add) {
        update_x(0, 0, n - 1, x, y, add);
    }

private:
    void build_y(int nodex, int lx, int rx, int nodey, int ly, int ry) {
        if (ly == ry) {
            if (lx == rx) {
                tree[nodex][nodey] = Node(arr[lx][ly]);
            } else {
                tree[nodex][nodey] = merg(tree[nodex * 2 + 1][nodey], tree[nodex * 2 + 2][nodey]);
            }
            return;
        }
        int mid = (ly + ry) / 2;
        build_y(nodex, lx, rx, nodey * 2 + 1, ly, mid);
        build_y(nodex, lx, rx, nodey * 2 + 2, mid + 1, ry);
        tree[nodex][nodey] = merg(tree[nodex][nodey * 2 + 1], tree[nodex][nodey * 2 + 2]);
    }

    void build_x(int nodex, int lx, int rx) {
        if (lx == rx) {
            build_y(nodex, lx, rx, 0, 0, m - 1);
            return;
        }
        int mid = (lx + rx) / 2;
        build_x(nodex * 2 + 1, lx, mid);
        build_x(nodex * 2 + 2, mid + 1, rx);
        merg_y(nodex, 0, 0, m - 1);
    }

    Node query_x(int node_x, int lx, int rx, int x1, int x2, int y1, int y2) {
        if (lx >= x1 && rx <= x2) {
            return query_y(node_x, 0, 0, m - 1, y1, y2);
        }
        if (x1 > rx || x2 < lx) {
            return Node(0);
        }
        int mid = (lx + rx) / 2;
        return merg(query_x(node_x * 2 + 1, lx, mid, x1, x2, y1, y2),
                    query_x(node_x * 2 + 2, mid + 1, rx, x1, x2, y1, y2));
    }

    Node query_y(int nodex, int nodey, int ly, int ry, int y1, int y2) {
        if (ly >= y1 && ry <= y2) {
            return tree[nodex][nodey];
        }
        if (y1 > ry || y2 < ly) {
            return Node(0);
        }
        int mid = (ly + ry) / 2;
        return merg(query_y(nodex, 2 * nodey + 1, ly, mid, y1, y2),
                    query_y(nodex, 2 * nodey + 2, mid + 1, ry, y1, y2));
    }

    void update_x(int nodex, int lx, int rx, int x, int y, int add) {
        if (lx == rx) {
            update_y(nodex, 0, 0, m - 1, y, add);
            return;
        }
        int mid = (lx + rx) / 2;
        if (x <= mid) {
            update_x(nodex * 2 + 1, lx, mid, x, y, add);
        } else {
            update_x(nodex * 2 + 2, mid + 1, rx, x, y, add);
        }

        update_merg_y(nodex, 0, 0, m - 1, y);
    }

    void update_y(int nodex, int nodey, int ly, int ry, int y, int add) {
        if (ly == ry) {
            if (ly == y) {
                int old_value = tree[nodex][nodey].sum;
                int nw_value = old_value + add;
                tree[nodex][nodey] = Node(nw_value);
            }
            return;
        }
        int mid = (ly + ry) / 2;
        if (y <= mid) {
            update_y(nodex, nodey * 2 + 1, ly, mid, y, add);
        } else {
            update_y(nodex, nodey * 2 + 2, mid + 1, ry, y, add);
        }
        tree[nodex][nodey] = merg(tree[nodex][nodey * 2 + 1], tree[nodex][nodey * 2 + 2]);
    }
};
