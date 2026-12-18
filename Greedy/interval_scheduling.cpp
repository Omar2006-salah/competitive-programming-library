// Interval scheduling: maximum number of non-overlapping intervals
// Sort by end time and take every interval that starts at or after the end of
// the last taken one. Sorting by end (not by start) is what makes it optimal.
// Complexity: O(n log n).
// Source: Notion note "Greedy Tricks"

#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define ln "\n"

  void solve()
{
    int n; cin >> n;
    vector<pair<int , int>>v(n);
    for(int i = 0; i < n; i++){
        int a , b; cin >> a >> b;
        v[i] = make_pair(a , b);
    }
    sort(all(v) , [&](const pair <int,int> &a , const pair<int , int> &b){
        if(a.second != b.second){
            return a.second < b.second;
        }
        return false;
    });
    int last = -1;
    int cnt = 0;
    for(int i = 0; i < n; i++){
        if(v[i].first >= last){
            cnt++;
            last = v[i].second;
        }
    }
    cout << cnt << ln;
}
  
