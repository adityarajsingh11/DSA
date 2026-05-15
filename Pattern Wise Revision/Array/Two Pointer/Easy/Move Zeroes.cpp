Input: nums = [0,1,0,3,12]
Output: [1,3,12,0,0]


class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int n = nums.size();

        int j =0;
        for(int i=0;i<n;i++){
            if(nums[i] != 0){
                swap(nums[i],nums[j]);
                j++;
            }
        }


    }
};

Main Idea
i → fast pointer
j → position to place next non-zero element