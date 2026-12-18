// 64-bit hash with a random per-run value (unsigned overflow as the modulus)
// No modular multiplication cost and no fixed modulus to attack: the base and
// the additive term are random, and unsigned long long overflow does the mod.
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
const int inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
uint64_t Random(){
    return uniform_int_distribution<uint64_t>(1, 10000000000ULL)(rng);
}
void solve()
{
    int n,q; cin >> n >> q;
    vector<int> arr1(n),arr2(n);
    set<int>nums;
    for(auto &it : arr1) {cin >> it; nums.insert(it);}
    for(auto &it : arr2) {cin >> it; nums.insert(it);}
    // give each elemnt random value for each hashing
    int k = 5;
    vector<unordered_map<int,uint64_t>>rand_vales(k);
    for(int i = 0; i < k; i++){
        for(auto &it : nums){
            if(rand_vales[i].count(it)) continue;
            rand_vales[i][it] = Random();
        }
    }
    // make prefix sum for each hashing
    vector<vector<uint64_t>>prefix_arr1(k , vector<uint64_t>(n));
    vector<vector<uint64_t>>prefix_arr2(k , vector<uint64_t>(n));
    for(int i = 0; i < k; i++){
        for(int j = 0; j < n; j++){
            prefix_arr1[i][j] = rand_vales[i][arr1[j]];
            if(j){
                prefix_arr1[i][j] = (prefix_arr1[i][j] + prefix_arr1[i][j-1]);
            }
        }
        for(int j = 0; j < n; j++){
            prefix_arr2[i][j] = rand_vales[i][arr2[j]];
            if(j){
                prefix_arr2[i][j] = (prefix_arr2[i][j] + prefix_arr2[i][j-1]);
            }
        }
    }
    while(q--){
        int l1 , r1 , l2 , r2;
        cin >> l1>>r1>>l2>>r2;
        l1--;r1--;l2--;r2--;
        auto can = true;
        for(int i = 0; i < k; i++){
            // get prefix sum for arr1
            uint64_t sum1 = 0 , sum2=0;
            if(l1){
                sum1 = (prefix_arr1[i][r1] - prefix_arr1[i][l1-1]);
            }
            else{
                sum1 = prefix_arr1[i][r1];
            }
            if(l2){
                sum2 = (prefix_arr2[i][r2] - prefix_arr2[i][l2-1]);
            }
            else{
                sum2 = prefix_arr2[i][r2];
            }
            if(sum1 != sum2){
                can = false;
            }
        }
        if(can){
            cout << "Yes" << ln;
        }
        else{
            cout << "No" << ln;
        }
    }
}
void read(){
    freopen("Files/in.txt", "r", stdin);
    freopen("Files/out.txt", "w", stdout);
}
signed main()
{
    Omar_Salah;
    read();
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
