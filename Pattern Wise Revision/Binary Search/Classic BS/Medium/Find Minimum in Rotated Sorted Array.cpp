Input: nums = [3,4,5,1,2]
Output: 1
Explanation: The original array was [1,2,3,4,5] rotated 3 times.



class Solution {
public:
    int findMin(vector<int>& nums) {
        int start = 0, end = nums.size()-1;

        int ans = nums[0];

        while(start <= end){
           int mid = start +(end-start)/2;

            // if the left part is sorted 
            if(nums[mid] >= nums[0])
            start = mid + 1;

            else{  // right part is sorted 
            ans = nums[mid];
            end = mid-1;

            }
        }
        return ans ;
    }
};