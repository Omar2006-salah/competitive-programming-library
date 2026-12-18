// Derangements D(n): permutations with no fixed point
// D(0) = 1, D(1) = 0, D(n) = (n-1) * (D(n-1) + D(n-2)).
// REVIEW: the note's snippet calls a modular namespace defined in another note
// and relies on a memo array initialised to -1; both are supplied below as
// scaffolding (marked in the file). The recurrence and the memo check are the
// note's own code.
// Source: Notion note "Combinatorics (part 2)"

#include <bits/stdc++.h>
using namespace std;

namespace Mod_Arthimitic {
    const int MOD = (int)1e9 + 7;
    int add(int a, int b) { return (a + b) % MOD; }
    int mul(long long a, long long b) { return (int)((a * b) % MOD); }
}
// REVIEW: the note's snippet relies on a modular namespace defined in another
// note and on a memo array initialised to -1; both are supplied here as
// scaffolding, the recurrence and the memo check are the note's own code.
int dp[1000005];
struct DpInit { DpInit() { memset(dp, -1, sizeof dp); } } dp_init;

int d(int n){
    if(n == 0){
        return 1;
    }
    if(n == 1){
        return 0 ;
    }
    if(n == 2){
        return 1;
    }
    auto &ret = dp[n];
    if(~ret) return ret;
    int sum = Mod_Arthimitic::add( d(n - 1) , d(n - 2));
    int res = Mod_Arthimitic::mul(sum , (n - 1));
    return ret = res;
}
