// Enumerate all divisors in O(sqrt n)
// Pair each i dividing n with n/i, and add n/i only when i*i != n so the
// square root is not inserted twice.
// Complexity: O(sqrt n).
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;

vector<int> getDivisors(int n) {
    vector<int> divisors;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            divisors.push_back(i);
            if (i * i != n) {
                divisors.push_back(n / i);
            }
        }
    }
    return divisors;
}
