class Solution {
public:
    vector<vector<int>> countFreq(vector<int>& arr) {
        unordered_map<int, int> freq;

        for (int i = 0; i < arr.size(); i++) {
            freq[arr[i]]++;
        }

        vector<vector<int>> ans;

        for (int i = 0; i < arr.size(); i++) {
            if (freq[arr[i]] > 0) {
                ans.push_back({arr[i], freq[arr[i]]});
                freq[arr[i]] = 0;
            }
        }

        return ans;
    }
};