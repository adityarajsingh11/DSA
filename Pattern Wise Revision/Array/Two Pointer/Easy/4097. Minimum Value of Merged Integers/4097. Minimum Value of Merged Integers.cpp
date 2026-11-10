class Solution {
public:
    int minMergedInteger(vector<int>& nums) {
        int n = nums.size();

        int i = 0;
        int j = 1;

        int ans = INT_MAX;

        while (i < n && j < n) {
            string sum = to_string(nums[i]) + to_string(nums[j]);

            int result = stoi(sum);

            ans = min(ans, result);  // Find minimum

            i += 2;
            j += 2;
        }

        return ans;
    }
};