// LeetCode 435 Non-overlapping Intervals: minimum removals
// Same greedy as interval scheduling, counting removals instead of kept
// intervals. Kept in the LeetCode class form the note uses.
// Complexity: O(n log n).
// Source: Notion note "Greedy Tricks"

#include <bits/stdc++.h>
using namespace std;

  class Solution {
    public:
        vector<vector<int>> merge(vector<vector<int>>& intervals) {
            sort(intervals.begin(), intervals.end());
            vector<vector<int>> result;
            result.push_back(intervals[0]);
            for(int i = 1 ; i < intervals.size() ; i++){
                if(intervals[i][0] >= result.back()[0] 
                &&intervals[i][0] <= result.back()[1] ){
                    result.back()[1] = max(intervals[i][1] , result.back()[1]);
                }
                else{
                    result.push_back(intervals[i]);
                }
            }
            return result;
        }
    };
  
