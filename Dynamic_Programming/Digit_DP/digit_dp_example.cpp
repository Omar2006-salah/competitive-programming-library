// Digit DP worked example from the note (state: position, tight, started...)
// The number is processed as a string, one digit per state, with a flag for
// whether the prefix still equals the bound. DP over digits keeps the state
// space around 19 * 2 * 10 instead of 1e18.
// Source: Notion note "DP Masks & Digits"

#include <bits/stdc++.h>
using namespace std;
// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
#define read                          \
    freopen("input.txt", "r", stdin); \
    freopen("output.txt", "w", stdout);
const int MOD = 1e9 + 7;
const ll inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
string k;
int d;
int n;
const int N = 1e5 + 5;
ll dp[N][105][2];
ll f(int i , int s , int t){
    // basecase
    if(i == n) return !s;
    auto &ret = dp[i][s][t];
    if(~ret) return ret;
    ret = 0;
    int up = t? k[i] - '0' : 9; // most i can emplace form(0 --> end)
    for(int j = 0; j <= up; j++){
        ret += (f(i + 1 , (s + j) % d , t && (j == up)) % MOD);
    }
    return ret;
}
void init(){
    cin >> k >> d;
    n = k.size();
    memset(dp , -1 , sizeof dp);
}
void solve()
{
    init();
    cout << (f(0 , 0 , 1) - 1 + MOD) % MOD << ln;
}
int main()
{
    Omar_Salah;
    //read
    int t = 1;
   // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
