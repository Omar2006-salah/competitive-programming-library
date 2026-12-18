// Enumerate divisors from a factorisation (prime -> exponent)
// DFS over the prime map: at each prime take every exponent from 0 to its
// count, multiplying as you go. Produces all divisors without a sqrt loop.
// Complexity: O(number of divisors * number of distinct primes).
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define all(x) (x).begin(), (x).end()
#define ln "\n"

ll fast_power(int n, int b) {
    ll res = 1;
    ll base = n ;
    while (b > 0) {
        if (b % 2 == 1)
            res = (res * base) ;
        base = (base * base) ;  
        b /= 2;
    }
    return res;
}

void solve()
{
    map<int, int> mp;
    mp[2] = 2;
    mp[3] = 4;
    mp[7] = 1;
    mp[11] = 3;
    vector<int> divisors;
    // iterator of map
    function<void(map<int, int>::iterator, int)> dfs = 
    [&](map<int, int>::iterator it, int sum)
    {
        if(it == mp.end()){
            divisors.push_back(sum);
            return;
        }
        auto [prime, freq] = *it;
        for (int cnt = 0; cnt <= freq; cnt++)
        {
            dfs(next(it), sum * (fast_power(prime, cnt)));
        }
    };
    dfs(mp.begin(), 1);
    sort(all(divisors));
    cout << divisors.size() << ln;
    for (auto x : divisors)
    {
        cout << x << ln;
    }
}
