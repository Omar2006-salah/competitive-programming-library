// Smallest prime factor sieve + factorisation
// spf[x] = smallest prime dividing x, built by sieving and only writing a value
// the first time a cell is reached. Factorising then divides by spf[x]
// repeatedly, which is O(log x) per query instead of O(sqrt x).
// Complexity: O(MAXN log log MAXN) build, O(log x) per factorisation.
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;

#define MAXN 100001 
vector<int> spf(MAXN + 1, 1);
// smallest prime factor
void sieve()
{
    spf[0] = 0;
    for (int i = 2; i <= MAXN; i++)
    {
        if (spf[i] == 1)
        {
            for (int j = i; j <= MAXN; j += i)
            {
                if (spf[j] == 1)
                    spf[j] = i;
            }
        }
    }
}
vector<pair<int, int>> getFactorization(int x)
{
    vector<pair<int, int>> ret;
    while (x != 1)
    {
        int cnt = 0, val = spf[x];
        while (x % val == 0)
        {
            cnt++;
            x = x / val;
        }
        ret.push_back({val, cnt});
    }
    return ret;
}
