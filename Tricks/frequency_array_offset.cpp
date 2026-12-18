// Frequency Array with an Offset (negative values)
// A plain frequency array needs value >= 0. Subtracting the minimum value
// shifts the whole range so the smallest element sits at index 0.
// Array size becomes max - min + 1 instead of max + 1.
// Complexity: O(n) time, O(max - min) memory.
// Source: Notion note "Frequency Array Trick"

#include <bits/stdc++.h>
using namespace std;
#define ln "\n"

void solve()
{
    vector<int> v = {1, 5, 5, 5, 25 , -30 , -30 , -50 , -50 , -50};
    int max_number = -1;
    int min_number = 1e5; // called Offset
    for (int i = 0; i < v.size(); i++)
    {
        max_number = max(max_number, v[i]);
        min_number = min(min_number , v[i]);
    }
    vector<int> freq(max_number - min_number + 1);
    for (int i = 0; i < v.size(); i++)
    {
        freq[v[i] - min_number]++;
    }
    cout << freq[-50 - min_number] << ln;
    
}
