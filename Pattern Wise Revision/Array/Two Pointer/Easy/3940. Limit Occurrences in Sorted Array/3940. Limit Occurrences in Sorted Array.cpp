class Solution {
public:
    vector<int> limitOccurrences(vector<int>& nums, int k) {
        int n = nums.size();

        int l = 1; // write pointer 
        int count = 1;

        for(int r=1;r<n;r++){  // r = read pointer 

            if(nums[r] == nums[r-1]){
                count++;
            }
            else{
                count = 1;
            }

            // Write till jab tak count <= k
            if(count <= k){
                nums[l] = nums[r];
                l++;
            }
        }

        nums.resize(l);
        return nums;


    }
};