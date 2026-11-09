// Method 1 : Brute Force

class Solution {
public:
    int countSuffix(vector<int>& nums, vector<int>& target) {

        int n = nums.size();
        int count = 0;

        for (int i = 0; i < n; i++) {

            vector<int> temp = nums;   // here we restore the original array for the next iteration

            // Sort suffix in descending order
            sort(temp.begin() + i, temp.end(), greater<int>());

            int part1 = 0;
            int part2 = 0;

            while (part1 < n && part2 < n) {

                if (temp[part1] == target[part2]) {
                    part1++;
                    part2++;
                }
                else {
                    break;
                }
            }

            if (part1 == n) {
                count++;
            }
        }

        return count;
    }
};

-----------------------------------------------------------------
// Method 2 : Optimized using Frequency Array and prefix concept

class Solution {
public:
    int countSuffix(vector<int>& nums, vector<int>& target) {

        int n = nums.size();

        // Step 1 -> Check whether both arrays have same elements
        vector<int> freq(100001, 0);

        for (int i = 0; i < n; i++) {
            freq[nums[i]]++;
            freq[target[i]]--;
        }

        for (int x : freq) {
            if (x != 0)
                return 0;
        }

        // Step 2 -> Find first mismatch
        int p = n;

        for (int i = 0; i < n; i++) {
            if (nums[i] != target[i]) {
                p = i;
                break;
            }
        }

        // Step 3 -> Find last increasing position in target
        int q = -1;

        for (int i = 0; i < n - 1; i++) {
            if (target[i] < target[i + 1]) {
                q = i;
            }
        }

        // Step 4: Count valid suffix starting positions
        return max(0, min(p, n - 1) - q);
    }
};