// Maximum XOR subarray using a binary trie of prefix xors
// subarray xor(l..r) = prefix[r] ^ prefix[l-1]. Keep every prefix xor in a
// binary trie; for each new prefix ask the trie for the value that maximises
// the xor with it. mx_bit is set to 9 here because the note's problem had small
// values - raise it to 30/31 for int range.
// Complexity: O(n * B), B = number of bits.
// Source: Notion note "Max xor subarray"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define fast                     \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 7;
const int inf = 1e18;
const int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1}, dy[8] = {0, 1, 0, -1, -1, 1, -1, 1};
// ============ MAIN SOLUTION ============
struct trie
{
    struct node
    {
        node *ch[2];
        int prefix;
        node()
        {
            ch[0] = ch[1] = nullptr;
            prefix = 0;
        }
    };
    node *root = new node();
    int mx_bit = 9;
    void insert(int x)
    {
        auto cur = root;
        for (int i = mx_bit; i >= 0; i--)
        {
            bool bit = (x >> i) & 1;
            if (cur->ch[bit] == nullptr)
            {
                cur->ch[bit] = new node();
            }
            cur = cur->ch[bit];
            cur->prefix++;
        }
    }
    int query(int x){
        // x ^ y is maximum
        // x is const and y elemnts in trie
        int res = 0;
        auto cur = root;
        for(int i = mx_bit;i >= 0; i--){
            bool bit = (x>>i)&1;
            if(bit){
                // we should go to branch 0
                if(cur->ch[0] != nullptr){
                    res |= (1<<i);
                    cur = cur->ch[0];
                }
                else{
                    // go to branch 1
                    cur = cur->ch[1];
                }
            }
            else{
                // we should go to branch 1
                if(cur->ch[1] != nullptr){
                    res |= (1<<i);
                    cur = cur->ch[1];
                }
                else{
                    // go to branch 0
                    cur = cur->ch[0];
                }
            }
            if(cur == nullptr){
                return res;
            }
        }
        return res;
    }
};
void solve()
{
    int n; cin >> n;
    trie tree;
    tree.insert(0);
    int mx = 0;
    int pre = 0;
    for(int i = 0; i < n; i++){
        int x; cin >> x;
        pre ^= x;
        mx = max(mx , tree.query(pre));
        tree.insert(pre);
    }
    cout << mx << ln;
}
signed main()
{
    fast;
    int t = 1;
     cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
