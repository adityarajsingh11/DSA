class Solution {
  public:
    int longestSubarrayDivK(vector<int>& nums, int k) {
        // Complete the function
        
        unordered_map<int,int>mp;

        mp[0] = -1;

        long long sum = 0;   // Use long long
        
        int ans = 0;

        for(int i=0;i<nums.size();i++){
            sum += nums[i];

            int rem = ((sum % k) + k) % k;

            if(mp.find(rem) != mp.end()){  // if same rem second time milta h 
               ans =max(ans,i-mp[rem]);
                
            }
            else{
                mp[rem] = i;  // storing the first occurence
            }

        }
        return ans;
    }
};