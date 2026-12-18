// Extended Euclidean algorithm
// Returns gcd(a, b) and fills x, y with a solution of a*x + b*y = gcd(a, b).
// Complexity: O(log min(a, b)).
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;

int extendedGCD(int a, int b, int &x, int &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int d = extendedGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}
