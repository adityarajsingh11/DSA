class Solution {
public:
    long long maximizeSum(vector<int>& nums, int k) {

        long long sum = 0;

        vector<int> gain;

        for(int i=0;i<nums.size();i++){
            sum += nums[i];


            string s = to_string(nums[i]);
            sort(s.begin(),s.end(),greater<char>());

            int newNum = stoi(s);
            gain.push_back(newNum-nums[i]);
        }

        sort(gain.begin(),gain.end(),greater<int>());

        for(int i=0;i<k;i++){
            sum += gain[i];
        }

        return sum;
        
    }
};