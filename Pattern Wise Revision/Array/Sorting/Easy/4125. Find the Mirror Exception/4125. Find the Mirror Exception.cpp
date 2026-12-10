class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        
        sort(nums.begin(), nums.end());

        for (int i = 0; i < nums.size(); i++) {

            // Skip duplicates
            if (i > 0 && nums[i] == nums[i - 1])
                continue;

            // Reverse the number
            int num = nums[i];
            int rev = 0;

            while (num > 0) {
                rev = rev * 10 + num % 10;
                num /= 10;
            }

            // Search reversed number using two pointers
            int left = 0, right = nums.size() - 1;
            bool found = false;

            while (left <= right) {
                int mid = left + (right - left) / 2;

                if (nums[mid] == rev) {
                    found = true;
                    break;
                }
                else if (nums[mid] < rev) {
                    left = mid + 1;
                }
                else {
                    right = mid - 1;
                }
            }

            if (!found)
                return nums[i];
        }

        return -1;
    }
};