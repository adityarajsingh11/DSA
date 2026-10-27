class Solution {
public:
    int maxFrequencyElements(vector<int>& nums) {
        int n = nums.size();

        unordered_map<int, int> freq;

        for (int i = 0; i < n; i++) {
            freq[nums[i]]++;
        }

        vector<int> arr;

        for (auto it : freq) {
            arr.push_back(it.second);
        }

        // Sort in decreasing order
        sort(arr.begin(), arr.end(), greater<int>());

        int ans = 0;

        ans += arr[0];

        for (int i = 1; i < arr.size(); i++) {
            if (arr[i] == arr[0]) {
                ans += arr[i];
            }
            else {
                break;
            }
        }

        return ans;
    }
};