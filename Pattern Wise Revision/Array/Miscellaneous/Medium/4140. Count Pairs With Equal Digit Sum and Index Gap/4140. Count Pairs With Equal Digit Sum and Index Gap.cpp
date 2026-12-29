// Brute Force 

class Solution {
public:

    // Calculate sum of digits
    int digitSum(int n) {

        int sum = 0;

        while (n > 0) {
            sum += n % 10;
            n = n / 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        long long ans = 0;

        for (int i = 0; i < n; i++) {

            for (int j = i + 1; j < n; j++) {

                if (j - i >= d &&
                    digitSum(nums[i]) == digitSum(nums[j])) {

                    ans++;
                }
            }
        }

        return ans;
    }
};



-----------------------------------------------------------------------------------------------------------------

// optimized approach - Using Hashing

class Solution {
public:

    int digitSum(int n) {

        int sum = 0;

        while (n > 0) {
            sum += n % 10;
            n = n / 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        unordered_map<int, int> mp;

        long long ans = 0;

        for (int j = d; j < n; j++) {

            // Add eligible previous index
            int i = j - d;

            mp[digitSum(nums[i])]++;

            // Count previous elements with same digit sum
            int sum = digitSum(nums[j]);

            ans += mp[sum];
        }

        return ans;
    }
};