Input: grid = [[1,3],[2,2]]
Output: [2,4]




class Solution {
public:
    vector<int> findMissingAndRepeatedValues(vector<vector<int>>& grid) {

        int n = grid.size();

        vector<int> freq(n*n + 1, 0);

        // count frequency
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){

                freq[grid[i][j]]++;
            }
        }

        int repeating = -1;
        int missing = -1;

        // find repeating and missing
        for(int i=1;i<=n*n;i++){

            if(freq[i] == 2)
                repeating = i;

            else if(freq[i] == 0)
                missing = i;
        }

        return {repeating, missing};
    }
};


-----------------------------------------------------------------------------------------------------------------
Input: arr[] = [1, 3, 3] 
Output: [3, 2]


class Solution {
  public:
    vector<int> findTwoElement(vector<int>& arr) {
        // code here
        int n = arr.size();
        
        
        vector<int>ans(2);
        
        for(int i =0;i<n;i++){
           arr[i]--; // decrement of 1 
        }
        
        // addition of N to store the two value i.e. occurencce and number
        for(int i =0;i<n;i++){
           arr[arr[i]%n] =  arr[arr[i]%n] +n;
        }
        
        // repeting the number 
        for(int i = 0; i<n;i++){ // size of count is n
            if(arr[i]/n == 2)
            ans[0] = i+1;
        }
        
        // find the missing number 
        for(int i = 0; i<n;i++){ // size of count is n
            if(arr[i]/n == 0)
             ans[1] = i+1;
        }
        
        return ans;
        
        
        
    }
};