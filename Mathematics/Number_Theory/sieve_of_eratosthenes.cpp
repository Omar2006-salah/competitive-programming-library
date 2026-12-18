// Sieve of Eratosthenes
// Marks every multiple of each prime starting from i*i (smaller multiples were
// already marked by a smaller prime).
// Complexity: O(N log log N) time, O(N) memory.
// Source: Notion note "Number theory Ecpc Refrence"

#include <bits/stdc++.h>
using namespace std;

vector<bool> sieve_of_eratosthenes(int N)
{
    vector<bool> is_prime(N, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= N + 1; ++i)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j < N; j += i)
            {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}
