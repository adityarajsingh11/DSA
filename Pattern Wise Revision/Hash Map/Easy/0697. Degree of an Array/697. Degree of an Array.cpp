// Method 1 

class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {

        
        unordered_map<int, int> freq;
        unordered_map<int, int> first;
        unordered_map<int, int> last;

        for (int i = 0; i < nums.size(); i++) {

            freq[nums[i]]++;

            if (first.find(nums[i]) == first.end()) {
                first[nums[i]] = i;
            }

            last[nums[i]] = i;
        }

        int degree = 0;

        for (auto x : freq) {
            degree = max(degree, x.second);
        }

        int ans = nums.size();

        for (auto x : freq) {

            int value = x.first;

            if (freq[value] == degree) {

                int length = last[value] - first[value] + 1;

                ans = min(ans, length);
            }
        }

        return ans;
    }
};

--------------------------------------------------------------------------------------------------------

// Method 2

class Solution {
public:
    int findShortestSubArray(vector<int>& nums) {

        unordered_map<int, int> freq;
        unordered_map<int, int> first;

        int degree = 0;
        int ans = nums.size();

        for (int i = 0; i < nums.size(); i++) {

            if (first.find(nums[i]) == first.end()) {
                first[nums[i]] = i;
            }

            freq[nums[i]]++;

            if (freq[nums[i]] > degree) {
                degree = freq[nums[i]];

                ans = i - first[nums[i]] + 1;
            }
            else if (freq[nums[i]] == degree) {
                ans = min(ans, i - first[nums[i]] + 1);
            }
        }

        return ans;
    }
};