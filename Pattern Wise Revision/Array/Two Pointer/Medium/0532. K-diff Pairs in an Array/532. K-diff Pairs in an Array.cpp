class Solution {
public:
    int findPairs(vector<int>& nums, int k) {

        if (k < 0) 
        return 0;

        int n = nums.size();
        sort(nums.begin(), nums.end());
        
        int start = 0, end = 1; // end always ahead of start

        int count = 0;
        
        while (start < n && end < n) {
            if (start != end && nums[end] - nums[start] == k) {
                count++;


                int a = nums[start];
                int b = nums[end];

                // Skip duplicates of both values
                while (start < n && nums[start] == a)
                    start++;

                while (end < n && nums[end] == b)
                    end++;
            }
            else if (nums[end] - nums[start] < k) {
                end++;   // difference badhane ke liye
            }
            else {
                start++; // difference kam karne ke liye
            }
        }
        return count;
    }
};