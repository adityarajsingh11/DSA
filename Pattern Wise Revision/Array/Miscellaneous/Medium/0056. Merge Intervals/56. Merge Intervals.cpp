// Method 1 : 2 Times Traversal

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();

        // sort the intervals 
        sort(intervals.begin(),intervals.end());
        vector<vector<int>>ans;

        for(int i=0;i<n;i++){
            int start = intervals[i][0];
            int end = intervals[i][1];
            if(!ans.empty() && end <= ans.back()[1] ){
                continue;
            }
            for(int j=i+1;j<n;j++){
                if(intervals[j][0] <= end){
                    end = max(end,intervals[j][1]);
                }
                else{
                    break;
                }
            }
            ans.push_back({start,end});
        }
        return ans;
    }
};


-----------------------------------------------------------------------------------------------------------------

// Method 2 : 1 Time Traversal

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        int n = intervals.size();

        // sort the intervals 
        sort(intervals.begin(),intervals.end());
        vector<vector<int>>ans;

        for(int i=0;i<n;i++){
            
            // not overlapping
            if(ans.empty() || intervals[i][0] > ans.back()[1] ){
                ans.push_back(intervals[i]);
            }
            else{  // overlap ho rha h 
                ans.back()[1] = max(ans.back()[1],intervals[i][1]);
            }
        }
        return ans;
    }
};