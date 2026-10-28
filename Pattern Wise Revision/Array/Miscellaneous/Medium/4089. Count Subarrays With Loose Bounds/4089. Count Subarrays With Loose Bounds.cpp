// Method 1 - Brute Force Approach


class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        int n = nums.size();
        long long ans = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (nums[j] < minK || nums[j] > maxK) {
                    break;
                }

                ans++;
            }
        }

        return ans;
    }
};

-------------------------------------------------------------------------------------------------------------

// Method 2 - Optimized Approach

class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        long long ans =0;

        int left = -1;

        for(int i=0;i<nums.size();i++){
            
            if(nums[i] < minK || nums[i] > maxK){
                left = i;
            }
            else{
                ans += i-left;
            }
        }

        return ans;
    }
};