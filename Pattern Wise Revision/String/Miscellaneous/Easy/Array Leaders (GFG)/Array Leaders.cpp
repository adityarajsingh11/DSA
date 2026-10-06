// Method 1 : TLE Happens 

class Solution {
  public:
    vector<int> leaders(vector<int>& arr) {
        // code here
        
        int n = arr.size();
        
        vector<int> ans;
        
        for(int i=0;i<n;i++){
            
            int current = arr[i];
            int big = true;
            
            for(int j=i;j<n;j++){
                if(current < arr[j]){
                    big = false;
                }
            }
            
            if(big == true){
                ans.push_back(current);
            }
        }
        
        return ans;
        
    }
};


--------------------------------------------------------------------------------------------------------------------

// Method 2 : Optimized Approach

class Solution {
public:
    vector<int> leaders(vector<int>& arr) {

        int n = arr.size();
        vector<int> ans;

        int maxi = arr[n - 1];
        ans.push_back(maxi);

        for(int i = n - 2; i >= 0; i--) {

            if(arr[i] >= maxi) {
                ans.push_back(arr[i]);
                maxi = arr[i];
            }
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};