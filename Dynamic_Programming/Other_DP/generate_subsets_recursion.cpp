// Generate all subsets / all sequences by take-or-leave recursion
// At each index you either take the element or leave it, and the base case
// records the current choice. This is the brute-force shape that DP later
// memoises.
// Complexity: O(2^n) outputs.
// Source: Notion note "Dynamic Programming (Basics)"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"

void rec(int i , int n , string way , vector<string> &ways){
    if(i >= n){
        if(i == n){
            ways.push_back(way);
        }
        return;
    }

    // Foreach Valid Options
    // Go One Step
    way += "1";
    rec(i + 1 , n  ,way , ways);
    way.pop_back();

    // Go 2 steps
    way += "2";
    rec(i + 2 , n  ,way , ways);
    way.pop_back();
}
void solve()
{
    vector<string> ways;
    ways.clear();
    string way;
    rec(0 , 5 , way , ways);
    for(auto x : ways){
        cout << x << ln;
    }
}
