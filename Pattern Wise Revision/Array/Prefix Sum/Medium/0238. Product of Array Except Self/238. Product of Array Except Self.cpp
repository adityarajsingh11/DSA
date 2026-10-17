// Brute Force Approach

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int>ans(n);

        for(int i=0;i<n;i++){
            int product = 1;
            for(int j=0;j<n;j++){
                if(i != j ){
                    product *= nums[j];
                }
            }
            ans[i] = product;
        }
        return ans;
    }
};

----------------------------------------------------------------------------------------------------------------

// Optimized Approach But using Extra Space

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int>ans(n);

       // Step 1: Prefix product
       vector<int>prefix(n);
        prefix[0] = 1;
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i-1]*nums[i-1];
        }

        // Step 2: Suffix product
        vector<int>suffix(n);
        suffix[n-1] = 1;
        for (int i = n - 2; i >= 0; i--) {
            suffix[i]= suffix[i+1]*nums[i+1];
        }

        for(int i=0;i<n;i++){
            ans[i] = prefix[i]*suffix[i];
        }
        return ans;
    }
};

----------------------------------------------------------------------------------------------------------------

// Optimized Approach Without Using Extra Space

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums){
        
        int n = nums.size();
        vector<int> ans(n, 1);

        // Step 1: Prefix product
        int prefix = 1;
        for (int i = 0; i < n; i++) {
            ans[i] = prefix;
            prefix *= nums[i];
        }

        // Step 2: Suffix product
        int suffix = 1;
        for (int i = n - 1; i >= 0; i--) {
            ans[i] *= suffix;
            suffix *= nums[i];
        }

        return ans;
    }
};

