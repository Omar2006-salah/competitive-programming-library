// Chinese Remainder Theorem for pairwise coprime moduli
// Builds the product of the moduli, then for each congruence adds
// rem[i] * (prod / num[i]) * inv(prod / num[i], num[i]).
// `inv` here is the iterative extended-gcd modular inverse.
// Complexity: O(k log M).
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;

int inv(int a, int m)
{
    int m0 = m, t, q, x0 = 0, x1 = 1;
    if (m == 1)
        return 0;
    while (a > 1)
    {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0)
        x1 += m0;
    return x1;
}

int findMinX(int num[], int rem[], int k)
{
    int prod = 1;
    for (int i = 0; i < k; i++)
        prod *= num[i];
    int result = 0;
    for (int i = 0; i < k; i++)
    {
        int pp = prod / num[i];
        result += rem[i] * inv(pp, num[i]) * pp;
    }
    return result % prod;
}
