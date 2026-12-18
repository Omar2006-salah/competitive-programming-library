// Binary exponentiation (fast power)
// Squares the base and halves the exponent, multiplying into the result on every
// set bit. This version is plain integer power (no modulus); the modular
// version is in mod_template.cpp.
// Complexity: O(log b).
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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
