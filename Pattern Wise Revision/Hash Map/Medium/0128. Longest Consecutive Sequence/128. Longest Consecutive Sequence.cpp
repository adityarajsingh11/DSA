// Method 1: Using Sorting

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        
        if(nums.empty()){
            return 0;
        }

        sort(nums.begin(),nums.end());

        int maxi = 1;
        int count = 1;

        for(int i=1;i<nums.size();i++){

            if(nums[i] == nums[i-1]){
                continue;   // Ignore the dplicates
            }

            else if(nums[i] == nums[i-1]+1){
                count++;
            }
            else{
                count = 1;
            }
            maxi = max(maxi,count);
        }

        return maxi;
    }
};


// Method 2: Using Hashing

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {

        unordered_set<int> st(nums.begin(), nums.end());

        int longest = 0;

        for(int num : st)
        {
            if(st.find(num - 1) == st.end())
            {
                int current = num;
                int count = 1;

                while(st.find(current + 1) != st.end())
                {
                    current++;
                    count++;
                }

                longest = max(longest, count);
            }
        }

        return longest;
    }
};