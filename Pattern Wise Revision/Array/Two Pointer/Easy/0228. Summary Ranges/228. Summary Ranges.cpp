class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {

        vector<string> ans;

        int n = nums.size();

        int i = 0;

        while(i < n){

            // Current range ka start
            int start = nums[i];

            // Jab tak consecutive numbers hain
            while(i + 1 < n && nums[i] + 1 == nums[i + 1]){
                i++;
            }

            // Current range ka end
            int end = nums[i];

            // Agar single element hai
            if(start == end){
                ans.push_back(to_string(start));
            }
            // Agar range hai
            else{
                ans.push_back(to_string(start) + "->" + to_string(end));
            }

            // Next range ke liye
            i++;
        }

        return ans;
    }
};