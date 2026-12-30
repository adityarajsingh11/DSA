// Brute Force Approach

class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;

        for(int i = 0; i < n; i++) {
            int count = 0;

            for(int j = i; j < n; j++) {

                if(nums[j] == nums[i]) {
                    count++;
                }

                if(nums[i] == nums[j] && count == 2) {
                    ans++;
                }
            }
        }

        return ans;
    }
};



------------------------------------------------------------------------------

// Optimized Approach - Hashing Using Set

class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        unordered_set<int> st;

        for(int i = 0; i < nums.size(); i++) {
            st.insert(nums[i]);
        }

        return nums.size() - st.size();
    }
};