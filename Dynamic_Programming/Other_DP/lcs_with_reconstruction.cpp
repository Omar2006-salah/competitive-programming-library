// LCS with output reconstruction
// Fill the usual lcs[i][j] table, then walk back from (n, m): equal characters
// come from the diagonal, otherwise move to the larger neighbour. The walk is
// the "build the answer" step that most DP solutions skip.
// Complexity: O(n*m) time and memory.
// Source: Notion note "DP Building Output"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"

vector<pair<string,string>> trace; // {"Add"|"Replace"|"Delete", text}

string a , b;
const int N = 1000;
int dp[N][N];
int f(int i , int j){
    if(i >= a.length() || j >= b.length()) return 0;
    auto &ret = dp[i][j];
    if(ret != -1) return ret;

    if(a[i] == b[j]){
        return ret = 1 + f(i + 1 , j + 1);
    }
    else{
        int c1 = f(i , j + 1);
        int c2 = f(i + 1 , j);
        return ret = max(c1 , c2);
    }
}
void init(){
    cin >> a >> b;
    memset(dp , -1 , sizeof dp);
}
void solve()
{
    init();
    cout << f(0 , 0) << ln;
}

void build(int i , int j){
    if(i >= a.length()){
        trace.push_back({"Add" , b.substr(j)});
        return;
    }
    if(j >= b.length()){
        trace.push_back({"Delete" , a.substr(i)});
        return;
    }

    if(a[i] == b[j]){
        build(i+ 1 , j + 1);
    }
    else{
        int c1 = 1 + f(i, j + 1);      // add
        int c2 = 1 + f(i + 1 , j + 1); // replace
        int c3 = 1 + f(i + 1 , j);     // delete

        int mn = min({c1 , c2 , c3});

        if(c1 == mn){
            trace.push_back({"Add" , string(1, b[j])});
            build(i , j + 1);
        }
        else if(c2 == mn){
            trace.push_back({"Replace" , string(1, b[j])});
            build(i + 1 , j + 1);
        }
        else{
            trace.push_back({"Delete" , string(1, a[i])});
            build(i + 1 , j);
        }
    }
}
