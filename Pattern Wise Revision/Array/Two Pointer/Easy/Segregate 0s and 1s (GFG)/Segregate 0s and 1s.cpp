Input: arr[] = [0, 1, 0, 1, 0, 0, 1, 1, 1, 0]
Output: [0, 0, 0, 0, 0, 1, 1, 1, 1, 1]
Explanation:  After segregation, all the 0's are on the left and 1's are on the right. Modified array will be [0, 0, 0, 0, 0, 1, 1, 1, 1, 1].


// User function template for C++

class Solution {
  public:
    void segregate0and1(vector<int> &arr) {
        // code here
        int n = arr.size();
        int start =0 , end = n-1;
        
        while(start < end){
            if(arr[start] == 0)
            start++;
            
            else{
                if(arr[end] == 0)
                swap(arr[start], arr[end]);
                
                else  // arr[end] == 1 hoga tho 
                end--;  // no change 
                
            }
        }
    }
};