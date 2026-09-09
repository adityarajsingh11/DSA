class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {

        sort(nums.begin(), nums.end()); // step 1: sort this is for vector not array

        int n = nums.size();
        vector<vector<int>> res;

        for (int i = 0; i < n - 2; i++) {
            if (i > 0 && nums[i] == nums[i - 1]) 
                continue; // skip duplicate nums[i]

            int target = 0;
            int ans = target-nums[i];
            int left = i + 1, right = n - 1;

            while (left < right) {
                int sum = nums[left] + nums[right];
                if (sum == ans) {
                    res.push_back({nums[i], nums[left], nums[right]});

                    // skip duplicate nums[left]
                    while (left < right && nums[left] == nums[left + 1]) left++;
                    // skip duplicate nums[right]
                    while (left < right && nums[right] == nums[right - 1]) right--;

                    left++;
                    right--;
                } 
                else if (sum < ans) {
                    left++;
                } 
                else {
                    right--;
                }
            }
        }
        return res;
    }
};
