class Solution {
public:
    
    int missingNumber(vector<int>& nums) {
        int n = nums.size();

        int total = n*(n+1)/2 ;
        int sum = 0;
        for(int i =0 ;i<n;i++){
            sum = sum+nums[i];
        }
        return total-sum;
    }
};






-----------------------------------------------------------------------------------------------------------------

// At gfg 

class Solution {
public:
    int missingNum(vector<int>& arr) {
        int n = arr.size() + 1;
        long long total = (long long)n * (n + 1) / 2; // Use long long to avoid overflow
        long long sum = 0;
        for (int i = 0; i < n - 1; i++) {
            sum += arr[i];
        }
        return total - sum;
    }
};


// increase size of total by 1 