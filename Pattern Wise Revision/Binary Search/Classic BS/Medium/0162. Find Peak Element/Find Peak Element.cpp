A peak element is an element that is strictly greater than its neighbors.

Input: nums = [1,2,3,1]
Output: 2
Explanation: 3 is a peak element and your function should return the index number 2.

class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int n = nums.size();
        int low = 0, high = n - 1;
        
        while (low < high) {
            int mid = low + (high - low) / 2;
            
            if (nums[mid] > nums[mid + 1]) {
                // mid ek peak ho sakta hai ya uske left me peak hoga
                high = mid;
            } else {
                // right side me peak hoga
                low = mid + 1;
            }
        }
        return low; // ya high dono same ho jayenge
    }
};
