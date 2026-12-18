// Disjoint Set Union: union by size + path compression
// find_root flattens the path on the way back (amortised near O(1)); union
// attaches the smaller set under the bigger one.
// same_group answers connectivity queries.
// Complexity: O(alpha(n)) amortised per operation.
// Source: Notion note "DSU"

#include <bits/stdc++.h>
using namespace std;

class DSU
{
public:
    vector<int> parents, sz;
    DSU(int n)
    {
        parents.resize(n + 1);
        sz.resize(n + 1);

        for (int i = 1; i <= n; i++)
        {
            parents[i] = i;
            sz[i] = 1;
        }
    }
    int find_root(int a)
    {
        if (a == parents[a])
            return a;

        return parents[a] = find_root(parents[a]); // path compression
    }

    void union_set(int a, int b)
    {
        a = find_root(a); // a now converted from --> node to the big parent of its set
        b = find_root(b); // b now converted from --> node to the big parent of its set
        // Note -->
        // 1- parents[b] = b , parents[a] = a
        if (a != b)
        {
            if (sz[a] < sz[b])
                swap(a, b);

            sz[a] += sz[b];
            parents[b] = a; // this make the big father of b is --> a
            // and sub nodes in graph b
            // when they ask for their father will go to a finally
        }
    }

    bool same_group(int a, int b)
    {
        return find_root(a) == find_root(b);
    }
};
