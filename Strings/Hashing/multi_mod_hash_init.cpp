// Multi-modulus hash setup (8 large primes, random base per modulus)
// Comparing several independent moduli makes a collision practically
// impossible: an adversary has to fool all of them at once.
// The note's rule: the modulus must be prime, and not the usual 1e9+7.
// Source: Notion note "Hashing"

#include <bits/stdc++.h>
using namespace std;

int add(int a, int b, int mod_i) { return (a % mod_i + b % mod_i) % mod_i; }

int sub(int a, int b, int mod_i) { return ((a % mod_i - b % mod_i) + mod_i) % mod_i; }

int mul(int a, int b, int mod_i) { return ((a % mod_i) * (b % mod_i)) % mod_i; }
int power(int a, int b, int mod_i)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
            res = mul(res, a, mod_i);
        a = mul(a, a, mod_i);
        b >>= 1;
    }
    return res;
}
int inv(int a, int mod_i) { return power(a, mod_i - 2, mod_i); }
int divide(int a, int b, int mod_i) { return mul(a, inv(b, mod_i), mod_i); }
const int MAX_HASH = 8;
int BASE[MAX_HASH];
int MODS[MAX_HASH];
void init_hash()
{

    int mods[MAX_HASH] = {
        1000000007,
        1000000009,
        1000000021,
        1000000033,
        1000000087,
        1000000093,
        1000000097,
        1000000103};

    int k = 8;

    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

    for (int i = 0; i < k; i++)
    {
        MODS[i] = mods[i];
        BASE[i] = uniform_int_distribution<int>(256, MODS[i] - 2)(rng);
    }
}
