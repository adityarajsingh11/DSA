class Solution {
public:
    int minimumDifference(vector<int>& nums, int k) {
        sort(nums.begin(),nums.end());

        int mini = INT_MAX;

        for(int i=0;i<=nums.size()-k;i++){

            int small = nums[i];
            int large = nums[i+k-1];

            int diff = large - small;

            mini = min(mini,diff);

        }

        return mini;
    }
};