// Maximum subarray sum (Kadane)
// Keep the best sum ending at the current index; either extend it with the next
// element or restart from that element.
// Complexity: O(n) time, O(1) memory.
// Source: Notion note "Max Subarray Sum"

#include <bits/stdc++.h>
using namespace std;

int maxSubArray(vector<int> &nums)
{
    int currSum = 0;
    int maxSum = INT_MIN;

    for (int val : nums)
    {
        currSum += val;
        maxSum = max(currSum, maxSum);
        if (currSum < 0)
        {
            currSum = 0;
        }
    }
    return maxSum;
}
