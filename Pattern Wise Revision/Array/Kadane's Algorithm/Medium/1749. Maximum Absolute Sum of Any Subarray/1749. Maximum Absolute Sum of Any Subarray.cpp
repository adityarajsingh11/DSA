class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {

        int maxSum = nums[0];
        int currMax = 0;

        int minSum = nums[0];
        int currMin = 0;

        for(int i=0;i<nums.size();i++){

            // Maximum Kadane
            currMax = max(nums[i],currMax + nums[i]);
            maxSum = max(maxSum,currMax);

             // Minimum Kadane
            currMin = min(nums[i],currMin + nums[i]);
            minSum = min(minSum,currMin);
        }

        return max(maxSum,abs(minSum));
    }
};