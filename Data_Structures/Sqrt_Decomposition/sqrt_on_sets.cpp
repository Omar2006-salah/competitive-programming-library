// Sqrt decomposition on a family of sets (small / large split)
// Sets are split by size around sqrt(total elements): small sets are updated
// element by element, large sets keep a lazy tag plus the number of elements
// they share with every other set, so a range-style add on a large set is O(1).
// A query then adds the lazy contribution of each large set through the
// intersection count.
// Complexity: O(sqrt) per update and query.
// Source: Notion note "Subset Sums" (the note's technique for that problem)

#define _CRT_SECURE_NO_WARNINGS
#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 7;
const int inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
pair<int,int> split(string &s){
    s.erase(0,2);
    string x1 = "" , x2 = "";
    bool x1_active = true;
    for(auto &c : s){
        if(c != ' '){
            if(x1_active){
                x1.push_back(c);
            }
            else{
                x2.push_back(c);
            }
        }
        else{
            x1_active = false;
        }
    }
    return {stoll(x1) , stoll(x2)};
};
int get_ask(string s){
    s.erase(0,2);
    return stoi(s);
}
void solve()
{
    int n,m,q; cin >>n>>m>>q;
    int sz = ceil(sqrt(n));
    vector<int> arr(n);
    vector<int>set_id;// -1 for small , 0,1,2 --> for larg
    vector<vector<int>>occ(n+1);
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }
    vector<vector<int>>sets(m);
    vector<int>sums_sets(m);
    vector<int>larg_id(m,-1);
    vector<int>rev_larg;
    int id = 0;
    for(int i = 0; i <m;i++){
        int k; cin >> k;
        vector<int>st;
        int cur_sum = 0;
        for(int j = 0; j<k;j++){
            int x; cin >> x;
            x--;
            occ[x].push_back(i);
            st.push_back(x);
            cur_sum += arr[x];
        }
        sets[i]=st;
        sums_sets[i] = cur_sum;
        if(k>sz){
            larg_id[i]=id++;
            rev_larg.push_back(i);
        }
    }
    vector<int>sum_larg(id);
    vector<int>lazy(id);
    vector<int>largsz(id);
    for(int j = 0; j < m; j++){
        if(larg_id[j]!=-1){
            sum_larg[larg_id[j]] = sums_sets[j];
            largsz[larg_id[j]] = sets[j].size();
        }
    }
    vector<vector<int>>inter_milan(m+1 , vector<int>(id+1,0));
    for(int i = 0; i <m;i++){
        if(larg_id[i] == -1) continue;
        for(auto &num : sets[i]){
            for(auto &set_i : occ[num]){
                inter_milan[set_i][larg_id[i]]++;
            }
        }
    }
    cin.ignore();
    auto update = [&](int set_id , int x){
        // check is small
        if(larg_id[set_id] == -1){
            // iterate its numbers
            for(auto &idx : sets[set_id]){
                arr[idx]+=x;
            }
            // update sum
            sums_sets[set_id] += (x * sets[set_id].size());
            for(int j = 0; j < id; j++){
                sum_larg[j] += 1ll * inter_milan[set_id][j] * x;
            }
        }
        else{
            // it is larg
            // make lazy on it
            int i_id = larg_id[set_id];
            lazy[i_id] += x;
            for(int j = 0; j < id; j++){
                int original_set_idx = rev_larg[j];
                sum_larg[j] += 1ll * inter_milan[original_set_idx][i_id] * x;
            }
        }
    };
    auto query = [&](int set_id) ->int{
        if(larg_id[set_id] == -1){
            int res = 0;
            for(auto &idx : sets[set_id]){
                res += arr[idx];
            }
            // take the lazy from larg
            for(int j = 0; j < id; j++){
                res += lazy[j] * inter_milan[set_id][j];
            }
            return res;
        }
        else{
            return sum_larg[larg_id[set_id]];
        }
    };
    while(q--){
        string line;
        getline(cin,line);
        if(line[0] == '+'){
            auto [set_id , add] = split(line);
            set_id--;
            update(set_id,add);
        }
        else{
            int set_id = get_ask(line);
            cout << query(set_id-1) << ln;
        }
    }
}
void read(){
    #ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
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
