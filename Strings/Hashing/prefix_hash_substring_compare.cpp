// Prefix hashes: compare any two substrings in O(1)
// pre[i] = hash of s[0..i]. hash(l..r) = (pre[r] - pre[l-1]) / base^l, which
// shifts the substring back to power 0. Then two substrings are equal iff their
// hashes are equal.
// This is a full program: it reads the string and q substring queries, and the
// note's original freopen lines (substrcmp.in/out) are kept as written.
// Complexity: O(n log n) build, O(log n) per query with power() on the fly.
// Source: Notion note "Hashing"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 9;
const int inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
int add(int a, int b) { return (a % MOD + b % MOD) % MOD; }

int sub(int a, int b) { return ((a % MOD - b % MOD) + MOD) % MOD; }

int mul(int a, int b) { return ((a % MOD) * (b % MOD)) % MOD; }
int power(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

int inv(int a) { return power(a, MOD - 2); }

int divide(int a, int b) { return mul(a, inv(b)); }
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int base = uniform_int_distribution<int>(256, MOD - 2)(rng);
void read(){
    freopen("substrcmp.in", "r", stdin);
    freopen("substrcmp.out", "w", stdout);
}
signed main()
{
    read();
    Omar_Salah;
     string s; 
     cin >>s;
    int n = s.length();
    vector<int>pre(n);
    pre[0] = s[0];
    for(int i = 1; i < n;i++){
        pre[i] = add(pre[i] , mul(s[i] , power(base , i)));
        pre[i] = add(pre[i] , pre[i-1]);
    }
    auto get_rang = [&](int l , int r){
        if(l){
            return divide(sub(pre[r] , pre[l-1]) , power(base, l));
        }
        else{
            return pre[r];
        }
    };
    int q; cin >> q;
    while(q--){
        int l1,r1,l2,r2;
        cin >> l1>>r1>>l2>>r2;
        l1--;l2--;r1--;r2--;
        auto x = (get_rang(l1,r1) == get_rang(l2,r2));
        if(x){
            cout << "Yes" << ln;
        }
        else{
            cout << "No" << ln;
        }
    }
    return 0;
}
