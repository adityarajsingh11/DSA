Input: nums = [1,7,3,6,5,6]
Output: 3
Explanation:
The pivot index is 3.
Left sum = nums[0] + nums[1] + nums[2] = 1 + 7 + 3 = 11
Right sum = nums[4] + nums[5] = 5 + 6 = 11


Brute Force Approach:

class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            int leftSum = 0, rightSum = 0;

            // left sum
            for (int j = 0; j < i; j++)
                leftSum += nums[j];

            // right sum
            for (int j = i + 1; j < n; j++)
                rightSum += nums[j];

            if (leftSum == rightSum)
                return i;
        }
        return -1;
    }
};


------------------------------------------------------------------------------------------------------------------------------



class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int n = nums.size();
        int totalSum = 0;

        for(int i = 0; i < n; i++) 
        totalSum += nums[i];
        
        int leftSum = 0;

        for(int i = 0; i < n; i++) {

            int rightSum = totalSum - leftSum - nums[i];

            if(leftSum == rightSum) 
            return i;

            leftSum += nums[i];  // yaha add karna hai
        }
        return -1;
    }
};
//leftSum me ab tak ke elements (i ke pehle wale) hone chahiye.

// Fir check karo leftSum == rightSum.

// Fir uske baad nums[i] ko leftSum me add karo.