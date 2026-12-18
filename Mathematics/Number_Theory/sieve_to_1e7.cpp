// Sieve up to 1e7 (memory-lean version)
// The note's version for the upper end of the usual limits; see
// sieve_of_eratosthenes.cpp for the general form.
// Complexity: O(N log log N).
// Source: Notion note "seive up yo 1e7"

#include <bits/stdc++.h>
using namespace std;

void linear_sieve() {

const int N = 10000000;
vector<int> lp(N+1);
vector<int> pr;

for (int i=2; i <= N; ++i) {
    if (lp[i] == 0) {
        lp[i] = i;
        pr.push_back(i);
    }
    for (int j = 0; i * pr[j] <= N; ++j) {
        lp[i * pr[j]] = pr[j];
        if (pr[j] == lp[i]) {
            break;
        }
    }
}

}
