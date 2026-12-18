// Fibonacci with memoisation (the note's first DP example)
// The recursion is unchanged; a dp array remembers states that would otherwise
// be recomputed, turning an exponential tree into O(n).
// Complexity: O(n) states, O(1) transition.
// Source: Notion note "Dynamic Programming (Basics)"

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define ln "\n"

ll dp[52];
ll fib(int n)
{
    if(dp[n] != -1){
        return dp[n];
    }
    if (n <= 1)
        return n;
    ll ans =  fib(n - 1) + fib(n - 2);
    dp[n] = ans;
    return ans;
}
void solve()
{
    memset(dp , -1 , sizeof dp);
    cout << fib(51) << ln; // Output : 20365011074
}
