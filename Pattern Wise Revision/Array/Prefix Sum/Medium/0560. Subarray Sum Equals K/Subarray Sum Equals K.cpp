Input: nums = [1,1,1], k = 2
Output: 2





Brute Force Approach:

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        int count = 0;

        for(int i =0;i<n;i++){
            int sum = 0;
            for(int j =i;j<n;j++){
                sum = sum+nums[j];

                if(sum == k)
                count++;
            }
        }
        return count;
    }
};



------------------------------------------------------------------------------------------------------------------------------


logic : prefixsum[j] - old_prefix = k



class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        int count = 0;

        vector<int> prefixsum(n,0);

        // find the prefix sum 
        prefixsum[0] = nums[0];
        for(int i =1;i<n;i++){
            prefixsum[i] = prefixsum[i-1] + nums[i];
        }

        // find the frequency using the map 
        unordered_map<int,int> m;

        for(int j =0;j<n;j++){

            if(prefixsum[j] == k)
            count++;


            int val = prefixsum[j] - k;
            if(m.find(val) != m.end()){
                count += m[val];
            }

            if(m.find(prefixsum[j]) == m.end()){
               m[prefixsum[j]] =0;
               }
            m[prefixsum[j]]++; // issi step m frequency add ho rhi h 
        }
        return count;

        
    }
};