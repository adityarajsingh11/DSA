Input: nums = [4,5,6,7,0,1,2], target = 0
Output: 4

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int start = 0, end = nums.size() - 1;
        int ans = -1;

        while (start <= end) {
            int mid = start + (end - start) / 2;

            if (nums[mid] == target)
                return mid;

            // left side is sorted    
            else if (nums[mid] >= nums[0]){
                if(nums[start] <= target && nums[mid] >= target)
                end =  mid-1;
                else
                start = mid+1;
            }
                
            // right side is sorted    
            else{
                if(nums[mid] <= target && nums[end] >= target)
                start = mid+1;
                else
                end = mid -1;
            }
        }

        return -1; // target not found
    }
};
