class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> res;

        for(int i = 0; i < n - 3; i++) {
            if(i > 0 && nums[i] == nums[i-1]) 
            continue; // skip duplicate i

            for(int j = i + 1; j < n - 2; j++) {
                if(j > i+1 && nums[j] == nums[j-1]) 
                continue; // skip duplicate j

                long long ans = (long long)target - nums[i] - nums[j];
                int left = j + 1, right = n - 1;

                while(left < right) {
                    long long sum = nums[left] + nums[right];

                    if(sum == ans) {
                        res.push_back({nums[i], nums[j], nums[left], nums[right]});

                        // skip duplicates
                        while(left < right && nums[left] == nums[left+1]) 
                        left++;

                        while(left < right && nums[right] == nums[right-1]) 
                        right--;

                        left++;
                        right--;
                    }
                    else if(sum < ans){
                        left++;
                    } 
                    else{
                        right--;

                    } 
                }
            }
        }
        return res;
    }
};
