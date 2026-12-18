// Interactive Problems: ask / flush / read template
// The judge hides the input. You print a query, flush, then read the answer.
// Step order is what matters: cout << query, cout.flush(), cin >> response.
// The example below guesses a hidden number in [1, 7] with at most two queries
// using the ">", "<" and "=" answers of the judge.
// Source: Notion note "Interactive Problems"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah ios::sync_with_stdio(false);cin.tie(NULL);
#define read freopen("input.txt", "r", stdin); freopen("output.txt", "w", stdout);
const int MOD = 1e9 + 7;
// ============ MAIN SOLUTION ============
string ask(int x){
    cout << "? " << x << ln;
    cout.flush();
    string res; cin >> res;
    return res;
}
void solve()
{
    string res = ask(4);
    if(res == "="){
        cout << "! " << 4 << ln;
    }
    else if (res == ">"){
        // 5 , 6 , 7
        res = ask(6);
        if(res == "="){
            cout << "! " << 6 << ln;
        }
        else if (res == ">"){
            cout << "! " << 7 << ln;
        }
        else{
            cout << "! " << 5 << ln;
        }
    }
    else{
        // 1 2 3
        res = ask(2);
        if(res == "="){
            cout << "! " << 2 << ln;
        }
        else if (res == ">"){
            cout << "! " << 3 << ln;
        }
        else{
            cout << "! " << 1 << ln;
        }
    }
    cout.flush();
}
int main()
{
    Omar_Salah;
    //read
    int t = 1;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}
