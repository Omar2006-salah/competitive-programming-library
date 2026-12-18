// Coordinate Compression
// Replaces every value by its rank among the sorted distinct values, so an
// array of arbitrary long long values can be used as an index (frequency array,
// Fenwick tree, segment tree) in O(1) lookups.
// Key idea: only the relative order matters, not the values themselves.
// Complexity: O(n log n) time, O(n) extra memory.
// Source: Notion note "Coordinate Compression"

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define all(x) (x).begin(), (x).end()

void Compress(vector<ll> &arr)
{
    int n = arr.size();
    vector<ll> v = arr;
    sort(all(v));
    v.erase(unique(all(v)), v.end());
    for(auto &it : arr){
        it = (lower_bound(all(v) , it) - v.begin());
    }
    // arr is compress
}
