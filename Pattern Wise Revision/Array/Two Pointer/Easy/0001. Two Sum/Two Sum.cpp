class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        
        int n = nums.size();
        vector<int> ans;
        for(int i =0; i<n-1;i++ ){
            for(int j =i+1;j<n;j++){
                if(nums[i]+nums[j] == target){
                    ans.push_back(i);
                    ans.push_back(j);
                    return ans;
                }
            }
        }
        return ans;
    }
};



-----------------------------------------------------------------------------------------------------------------


class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {

        vector<pair<int,int>> arr;

        for(int i=0;i<nums.size();i++){
            arr.push_back({nums[i], i});
        }

        sort(arr.begin(), arr.end());

        int left = 0;
        int right = nums.size()-1;

        while(left < right){

            int sum = arr[left].first + arr[right].first;

            if(sum == target){

                return {
                    arr[left].second,
                    arr[right].second
                };
            }

            else if(sum < target){
                left++;
            }

            else{
                right--;
            }
        }

        return {};
    }
};

// we can also use two pointer approach to solve this problem but we need to sort the array first and then we can use two pointers to find the target sum.