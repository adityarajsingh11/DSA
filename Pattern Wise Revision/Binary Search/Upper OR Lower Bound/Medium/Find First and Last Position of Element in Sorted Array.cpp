Input: nums = [5,7,7,8,8,10], target = 8
Output: [3,4]

// Brute Force 

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int n = nums.size();
        vector<int> ans(2, -1); // default [-1, -1]

        // Find first occurrence
        for(int i = 0; i < n; i++) {
            if(nums[i] == target) {
                ans[0] = i;
                break;
            }
        }

        // Find last occurrence
        for(int j = n-1; j >= 0; j--) {
            if(nums[j] == target) {
                ans[1] = j;
                break;
            }
        }

        return ans;
    }
};

-----------------------------------------------------------------------------------------------------------------

// Binary Search

class Solution {
public:

    int firstOcc(vector<int>& nums, int target){

        int low = 0;
        int high = nums.size()-1;

        int ans = -1;

        while(low <= high){

            int mid = low + (high-low)/2;

            if(nums[mid] == target){

                ans = mid;

                high = mid - 1; // move left shayad udar target mil jaye phele ya first pos 
            }

            else if(nums[mid] < target){
                low = mid + 1;
            }

            else{
                high = mid - 1;
            }
        }

        return ans;
    }

    int lastOcc(vector<int>& nums, int target){

        int low = 0;
        int high = nums.size()-1;

        int ans = -1;

        while(low <= high){

            int mid = low + (high-low)/2;

            if(nums[mid] == target){

                ans = mid;

                low = mid + 1; // move right  shayd last wala right m ho isliye 
            }

            else if(nums[mid] < target){
                low = mid + 1;
            }

            else{
                high = mid - 1;
            }
        }

        return ans;
    }

    vector<int> searchRange(vector<int>& nums, int target) {

        return {
            firstOcc(nums, target),
            lastOcc(nums, target)
        };
    }
};