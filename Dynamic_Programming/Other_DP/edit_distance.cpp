// Edit distance (insert / delete / replace)
// dp[i][j] over the two prefixes; equal characters cost nothing, otherwise
// 1 + the best of the three operations. The reconstruction walk in the note's
// LCS file uses the same table.
// Complexity: O(n * m) time and memory.
// Source: Notion Note "Edit Distance"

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
string a , b;
const int N = 5e3 + 5;
int dp[N][N];
int f(int i , int j){
    if(i >= a.length()) return b.length() - j;
    if(j >= b.length()) return a.length() - i;
    auto &ret = dp[i][j];
    if(ret != -1) return ret;
    if(a[i] == b[j]){
        return ret = f(i + 1 , j + 1);
    }
    else{
        // add
        int c1 = 1 + f(i, j + 1);
        // replace
        int c2 = 1 + f(i + 1 , j + 1);
        // delete
        int c3 = 1 + f(i + 1 , j);
        return ret = min({c1 , c2 , c3});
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
