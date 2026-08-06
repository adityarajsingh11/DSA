class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;
        for(int i=0;i<nums.size();i++){
            ans ^= nums[i];
        }
        return ans;
    }
};

// using XOR operator we can find the single number in the array because all the duplicate numbers will cancel each other out and we will be left with the single number.