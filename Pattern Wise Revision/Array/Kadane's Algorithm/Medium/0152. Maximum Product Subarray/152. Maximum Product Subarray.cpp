// Approach: Using Prefix and Suffix Product

class Solution {
public:
    int maxProduct(vector<int>& nums) {

        int n = nums.size();
        int prefix = 1, suffix=1;
        int maxi = INT_MIN;

        for(int i=0;i<n;i++){
            if(prefix == 0) 
            prefix=1;
            
            if(suffix == 0) 
            suffix =1;

            prefix = prefix * nums[i];
            suffix = suffix * nums[n-i-1];
           
           maxi = max(maxi , max(prefix,suffix));

        }


        return maxi;
    }
};

------------------------------------------------------------------

// Modified Approach: Using Kadane's Algorithm for Maximum Product Subarray

class Solution {
public:
    int maxProduct(vector<int>& nums) {

        int maxi = nums[0];
        int mini = nums[0];
        int ans = nums[0];

        for(int i = 1; i < nums.size(); i++) {
            int x = nums[i];

            if(x < 0)
                swap(maxi, mini);

            maxi = max(x, maxi * x);
            mini = min(x, mini * x);

            ans = max(ans, maxi);
        }

        return ans;
    }
};