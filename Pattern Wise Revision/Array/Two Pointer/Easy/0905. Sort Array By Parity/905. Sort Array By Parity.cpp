class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {
        

        vector<int> ans(nums.size());

        int start=0;
        int end = nums.size()-1;


        for(int i=0;i<nums.size();i++){
            if(nums[i] % 2 == 0){  // even number 
                ans[start] = nums[i];
                start++;
            }
            else{
                ans[end] = nums[i];
                end--;

            }
        }

        return ans;
    }
};


-----------------------------------------------------------------------------

// GFG Code

class Solution {
public:
    void sortIt(vector<int>& nums) {

        vector<int> odd;
        vector<int> even;

        // Separate odd and even numbers
        for(int i = 0; i < nums.size(); i++) {

            if(nums[i] % 2 == 0) {
                even.push_back(nums[i]);
            }
            else {
                odd.push_back(nums[i]);
            }
        }

        // Odd -- descending
        sort(odd.begin(), odd.end(), greater<int>());

        // Even -- ascending
        sort(even.begin(), even.end());

        // Put odd numbers first
        int index = 0;

        for(int i = 0; i < odd.size(); i++) {
            nums[index] = odd[i];
            index++;
        }

        // Put even numbers after odd
        for(int i = 0; i < even.size(); i++) {
            nums[index] = even[i];
            index++;
        }
    }
};