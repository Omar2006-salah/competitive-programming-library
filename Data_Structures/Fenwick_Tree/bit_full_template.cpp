// Fenwick Tree (Binary Indexed Tree), 1-indexed
// Point add, prefix sum, range sum, point set, plus lower_bound on the prefix
// sums (first index whose prefix sum is >= x) using the binary lifting loop.
// The internal size is rounded up to a power of two, which is what makes the
// lower_bound descent work.
// Complexity: O(log n) per operation, O(n) memory.
// Source: Notion note "Binary Indexed Tree ( Just Template)"

#include <bits/stdc++.h>
using namespace std;

// 1-indexed
struct BIT { // 1-indexed

    int n;
    vector<long long> b;

    BIT(int sz) {
        n = 1;
        while(n < sz) n*=2 ;
        b.assign(n + 1, 0);
    }

    long long get(int idx) {
        long long res = 0;
        while (idx > 0) {
            res += b[idx];
            idx -= idx & -idx;
        }
        return res;
    }
    // add value to idx
    void add(int idx, int v) {
        while (idx <= n) {
            b[idx] += v;
            idx += idx & -idx;
        }
    }
    // get sum in range
    long long get(int l, int r) {
        return get(r) - get(l - 1);
    }
    // get value of value
    long long get_idx(int idx) {
        return get(idx) - get(idx - 1);
    }
    // set idx to another
    void set(int idx, int v) {
        int old = get_idx(idx);
        add(idx, -old + v);
    }
    // lower bound of prefix sum
    int lower_bound(long long sum) {
        int idx=0 ;
        for(int step = n ; step >= 1 ; step >>= 1) {
            if(b[idx + step] < sum) {
                sum -= b[idx + step] ;
                idx += step ;
            }
        }

        return idx + 1 ;
    }
};
