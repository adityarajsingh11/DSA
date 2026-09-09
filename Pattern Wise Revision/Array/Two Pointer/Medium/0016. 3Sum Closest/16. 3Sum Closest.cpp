class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        
        sort(nums.begin(), nums.end());

        int n = nums.size();

        int ans = nums[0] + nums[1] + nums[2];

        for(int i = 0; i < n - 2; i++) {

            int left = i + 1;
            int right = n - 1;

            while(left < right) {

                int curr = nums[i] + nums[left] + nums[right];

                // Check closest
                if(abs(target - curr) < abs(target - ans)) {
                    ans = curr;
                }

                // Same distance -> maximum sum
                else if(abs(target - curr) == abs(target - ans)) {
                    ans = max(ans, curr);
                }

                // Move pointers
                if(curr < target) {
                    left++;
                }
                else if(curr > target) {
                    right--;
                }
                else {
                    // Exact target found
                    return curr;
                }
            }
        }

        return ans;
    }
};