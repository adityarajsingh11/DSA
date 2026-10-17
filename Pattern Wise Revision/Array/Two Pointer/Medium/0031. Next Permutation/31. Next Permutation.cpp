class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int pivot = -1;

        // using the concept of the pivot and the two pointer approach

        // Finding the pivot element 
        for(int i=n-2;i>=0;i--){
            if(nums[i] < nums[i+1]){
                pivot = i;
                break;
            }
        }

        if(pivot == -1){
            reverse(nums.begin(),nums.end());
            return;
        }

        // swap the pivot with the greater the pivot rightmost
        for(int i = n - 1; i > pivot; i--) {
            if(nums[i] > nums[pivot]) {
                swap(nums[i], nums[pivot]);
                break;
            }
        }

        // and ab pivot ke aage portion ko reverse kr do

        int i = pivot+1;
        int j = n-1;
        while(i<j){
            swap(nums[i],nums[j]);
            i++;
            j--;
        }
        
    }
};