// N-Queens by backtracking (n = 10)
// is_safe checks the row, the column and both diagonals; placing a queen and
// removing it again is the backtracking step. The board is stored as
// array<array<char, n>, n> and every complete board is collected.
// Source: Notion note "Backtracking"

#include <bits/stdc++.h>
using namespace std;

const int n = 10;
array<array<char, n>, n> grid;
vector<array<array<char, n>, n>> v;
bool is_safe(int x, int y)
{
    // Check Row
    // y is the column
    for (int i = 0; i < n; i++)
    {
        if (grid[x][i] == 'Q')
        {
            return false;
        }
    }
    // Check Column
    for (int i = 0; i < n; i++)
    {
        if (grid[i][y] == 'Q')
        {
            return false;
        }
    }
    // Check top right
    int r = x , c = y;
    while(r >= 0 && c < n){
        if(grid[r][c] == 'Q'){
            return false;
        }
        r--;
        c++;
    }
    // Check top left
    r = x , c = y;
    while(r >= 0 && c >= 0){
        if(grid[r][c] == 'Q'){
            return false;
        }
        r--;
        c--;
    }
    // Check Bottom Right
    r = x , c = y;
    while(r < n && c < n){
        if(grid[r][c] == 'Q'){
            return false;
        }
        r++;
        c++;
    }
    // Check Bottom Left
    r = x , c = y;
    while(r < n && c >= 0){
        if(grid[r][c] == 'Q'){
            return false;
        }
        r++;
        c--;
    }
    return true;
}
void rec(int row) {
    if (row == n) {
        v.push_back(grid);
        return;
    }

    for (int col = 0; col < n; col++) {
        if (is_safe(row, col)) {
            grid[row][col] = 'Q'; // do
            rec(row + 1); // recurse
            grid[row][col] = '.'; // undo
        }
    }
}
