class Solution {
public:
    int countKDifference(vector<int>& nums, int k) {

        int n = nums.size();
        int count = 0;

        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {

                if(abs(nums[i] - nums[j]) == k) {
                    count++;
                }
            }
        }

        return count;
    }
};

------------------------------------------------------------------------------------------------

// optimized approach using hashing

class Solution {
public:
    int countKDifference(vector<int>& nums, int k) {

        unordered_map<int, int> mp;
        int count = 0;

        for (int i = 0; i < nums.size(); i++) {

            count += mp[nums[i] - k];
            count += mp[nums[i] + k];

            mp[nums[i]]++;
        }

        return count;
    }
};