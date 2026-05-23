class Solution {
public:

    void rev(vector<int>& nums, int l, int r){

        while(l < r){
            swap(nums[l], nums[r]);
            l++;
            r--;
        }
    }

    void rotate(vector<int>& nums, int k) {

        int n = nums.size();

        k = k % n;

        // reverse whole array
        rev(nums, 0, n-1);

        // reverse first k elements
        rev(nums, 0, k-1);

        // reverse remaining elements
        rev(nums, k, n-1);
    }
};


// this is two pointer approach, we are reversing the whole array first then reversing the first k elements and then reversing the remaining elements. This way we can rotate the array in O(n) time and O(1) space.



-----------------------------------------------------------------------------------------------------------------

class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        
        // creating the temp vector for the rotating  
        vector<int> temp(nums.size());

        for(int i =0 ; i< nums.size();i++){
            temp[(i+k)%nums.size()] = nums[i];
        }
        
        // copy temp into the temp
         nums = temp ;
    }
};


// this is not the optimal solution, we are using extra space for the temp vector, the time complexity is O(n) and space complexity is O(n).