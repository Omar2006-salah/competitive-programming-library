// Count the ways to reach n with fixed steps (recursive DP skeleton)
// The state is the current index, the transition tries every allowed move.
// Source: Notion note "Dynamic Programming (Basics)"

#include <bits/stdc++.h>
using namespace std;

int rec(int i , int n){
    if(i == n){
        return 1;
    }
    if(i > n){
        return 0;
    }
    int ch1 = rec(i + 1 , n);
    int ch2 = rec(i + 2 , n);
    return ch1 + ch2;
}
