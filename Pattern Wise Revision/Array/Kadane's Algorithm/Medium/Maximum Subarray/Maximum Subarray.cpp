Input: nums = [-2,1,-3,4,-1,2,1,-5,4]
Output: 6
Explanation: The subarray [4,-1,2,1] has the largest sum 6.


Brute Force Approach:


class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size();
        int maxi = INT_MIN;
        for(int i =0 ; i<n ;i++){
            int prefix = 0;
            for(int j =i ;j<n ;j++){
                prefix = prefix + nums[j];
                maxi = max(prefix,maxi);
            }
        }
        return maxi;
    }
};

------------------------------------------------------------------------------------------------------------------------------

class Solution {
public:
    int maxSubArray(vector<int>& nums) {

        int n = nums.size();

        int maxi = INT_MIN;
        int prefix = 0;

        for(int i=0 ;i<n ;i++){
            
            prefix = prefix + nums[i];
            maxi = max(prefix,maxi);

            if(prefix < 0) // if the prefix is negative make it 0
            prefix = 0;
        }
       
        return maxi;
    }
};

