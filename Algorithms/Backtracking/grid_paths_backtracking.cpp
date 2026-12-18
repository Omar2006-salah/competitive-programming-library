// Backtracking on a grid: explore a cell, recurse, then undo the choice
// The grid, the visited mark and the target are state; a wrong branch is undone
// on the way back so the next branch starts clean.
// Source: Notion note "Backtracking"

#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
const int MY_MOD = 1e9 + 7;
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
// ============ Cofing ============
const int n = 7;
char grid[n][n];
vector<string> all_paths;
// foreach valid options
// Do
// recurse
// Undo
string path;
void rec(int x, int y, int n)
{


    // try right --> Options 1
    if (y + 1 < n && grid[x][y + 1] != '#')
    {
        path.push_back('R'); // Do
        rec(x, y + 1, n);    // Recurse
        path.pop_back();     // Undo  why making undo as backtracking in to foreach valid options
    }
    // try down --> Option 2
    if (x + 1 < n && grid[x + 1][y] != '#')
    {
        path.push_back('D'); // Do
        rec(x + 1, y, n);    // Recurse
        path.pop_back();     // Undo  why making undo as backtracking in to foreach valid options
    }
}
int main()
{
    Omar_Salah
        // full grid
        for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }
    rec(0 , 0 , n);
    for(auto path : all_paths){
        cout << path << ln;
    }
    return 0;
}
