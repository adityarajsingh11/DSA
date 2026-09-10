class Solution {
public:
    int countTriplets(int sum, vector<int>& nums) {

        sort(nums.begin(), nums.end());

        int n = nums.size();
        int count = 0;

        for(int i = 0; i < n - 2; i++) {

            int left = i + 1;
            int right = n - 1;

            while(left < right) {

                int currSum = nums[i] + nums[left] + nums[right];

                if(currSum < sum) {

                    // All elements between left and right
                    // will also make sum < target
                    count += right - left;

                    left++;
                }
                else {
                    right--;
                }
            }
        }

        return count;
    }
};