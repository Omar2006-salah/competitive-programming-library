// Sqrt Decomposition: point update + range min query
// The array is split into blocks of size sqrt(n). Each block stores the merge
// (here min) of its elements. A range query merges the two partial border
// blocks element by element and every full block in O(1).
// Point update: O(sqrt n) (rebuild one block). Range query: O(sqrt n).
// Better than a segment tree only in constant factor; range updates belong to
// lazy segment tree instead.
// Source: Notion note "Square root Algorithm"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"
const int inf = (int)1e9;

const int N = 2e5 + 5 , SQ = ceil(sqrt(N));
int merg(int a , int b){
    return min(a,b);
}
void solve(){
    int n , q; cin >> n >> q;
    vector<int> arr(n);
    for(auto &it : arr) cin >> it;
    // build blocks info 
    vector<int>block_ans(SQ , inf);
    for(int i = 0; i < n; i++){
        int b_i = i/SQ;
        block_ans[b_i] = merg(block_ans[b_i] , arr[i]);
    }
    auto update = [&](int i , int v){
        arr[i] = v;
        int b_i = i/SQ;
        int left = i - (i%SQ);
        int right = min(n-1,left+SQ-1);
        int res = inf;
        for(int j = left;  j<=right;j++){
            res = merg(res , arr[j]);
        }
        block_ans[b_i] = res;
    };
    auto query = [&](int l , int r){
        // left
        int res = inf;
        while(l<= r && l%SQ){
            res = merg(res , arr[l]);
            l++;
        }
        // blocks
        while(l + SQ - 1 <= r){
            res = merg(res , block_ans[l/SQ]);
            l +=SQ;
        }
        // end
        while(l <= r){
            res = merg(res , arr[l]);
            l++;
        }
        return res;
    };
    while(q--){
        int t; cin >> t;
        if(t == 1){
            int pos , val; cin >> pos >> val;
            pos--;
            update(pos,val);   
        }
        else{
            int l,r;cin>>l>>r;
            l--;r--;
            cout << query(l,r) <<ln;
        }
    }
}
