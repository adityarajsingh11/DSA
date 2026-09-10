class Solution {
public:
    int countSum(vector<int>& arr, int target) {

        int n = arr.size();
        int count = 0;

        unordered_map<int, int> freq;

        for(int i = 0; i < n - 1; i++) {

            // Find second pair
            for(int j = i + 1; j < n; j++) {

                int sum = arr[i] + arr[j];

                int required = target - sum;

                count += freq[required];
            }

            // Store first pair sums
            for(int j = 0; j < i; j++) {

                int sum = arr[i] + arr[j];

                freq[sum]++;
            }
        }

        return count;
    }
};