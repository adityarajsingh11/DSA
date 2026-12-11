class Solution {
public:
    int countDominantElements(vector<int>& nums) {
        int n = nums.size();

        if (n == 1) {
            return 1; // Assuming a single element is dominant
        }

        int count = 0;

        if (nums[0] >= nums[1]) {
            count++;
        }

        for (int i = 1; i < n - 1; i++) {
            if ((long long)nums[i] * 2 >= nums[i - 1] + nums[i + 1]) {
                count++;
            }
        }

        if (nums[n - 1] >= nums[n - 2]) {
            count++;
        }

        return count;
    }
};