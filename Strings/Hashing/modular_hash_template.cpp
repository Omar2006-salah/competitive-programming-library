// Polynomial (rolling) hash template over a single prime modulus
// hash(s) = sum s[i] * base^i mod MOD. add/sub/mul/power/inv/divide wrap the
// modular arithmetic, and `base` is drawn at random at run time so a test set
// cannot be built against a fixed base.
// Complexity: O(|s| log |s|) with this power-per-position form; O(|s|) if you
// keep a running power instead.
// Source: Notion note "Hashing"

#include <bits/stdc++.h>
using namespace std;
const int MOD = (int)1e9 + 7;

int add(int a, int b) { return (a % MOD + b % MOD) % MOD; }

int sub(int a, int b) { return ((a % MOD - b % MOD) + MOD) % MOD; }

int mul(int a, int b) { return ((a % MOD) * (b % MOD)) % MOD; }
int power(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

int inv(int a) { return power(a, MOD - 2); }

int divide(int a, int b) { return mul(a, inv(b)); }
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int base = uniform_int_distribution<int>(256, MOD - 2)(rng);
auto hash = [](string &a){
        int cur = 0;
        for(int i = 0; i < a.size();i++){
            cur = add(mul(a[i] , power(base , i)) , cur);
        }
        return cur;
    };
