// Rolling hash: count occurrences of a pattern as a window over the text
// Slide a window of |t| characters over s, maintaining the window hash by
// removing the first character (subtract s[l] * base^0, divide by base) and
// adding the new character at the top power.
// Complexity: O(|s| log |s|) with per-step power(); O(|s|) with precomputed powers.
// Source: Notion note "Hashing"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"
const int MOD = (int)1e9 + 7;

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
auto hash = [](string &a){
        int cur = 0;
        for(int i = 0; i < a.size();i++){
            cur = add(mul(a[i] , power(base , i)) , cur);
        }
        return cur;
    };

void solve()
{
    string s , t; cin >> s >> t;
    auto hash = [](string &a){
        int cur = 0;
        for(int i = 0; i < a.size();i++){
            cur = add(mul(a[i] , power(base , i)) , cur);
        }
        return cur;
    };
    string win = "";
    for(int i = 0; i <t.size(); i++){
        win.push_back(s[i]);
    }
    int window_hash = hash(win);
    int target_hash = hash(t);
    int count = 0;
    int l = 0 , r = t.length() - 1;
    while(r + 1  < s.length()){
        count += (window_hash == target_hash);
        // erase
        window_hash = sub (window_hash ,  mul(s[l] , power(base , 0)));
        // divide base
        window_hash = divide(window_hash , base);
        // add
        window_hash = add(mul(s[r+1] , power(base , t.length() - 1)) , window_hash);
        l++;
        r++;
    }
    count += (window_hash == target_hash);
    cout << count << ln;
}
