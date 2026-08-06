Input: nums = [-1,0,3,5,9,12], target = 9
Output: 4
Explanation: 9 exists in nums and its index is 4


class Solution {
public:
    int search(vector<int>& nums, int target) {

        int n = nums.size();
        int start = 0 ,end = n-1;
        

        while(start <= end){
        int mid = start + (end-start)/2;
        
            if(nums[mid] == target)
            return mid;

            else if(nums[mid] < target)
            start = mid+1;

            else
            end = mid-1;

        }
        // If we reach here, then element was not present
        return -1;
        
    }
};