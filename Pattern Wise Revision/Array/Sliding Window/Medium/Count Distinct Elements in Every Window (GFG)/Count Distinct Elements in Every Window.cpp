class Solution {
  public:
    vector<int> countDistinct(vector<int> &arr, int k) {
        // code here
        int n = arr.size();
        
        vector<int> ans;
        
       unordered_map<int,int> mp;
       
       
       // This is for the first window
       for(int i=0;i<k;i++){
           mp[arr[i]]++;
       }
       
       ans.push_back(mp.size());
       
       
       // for the remaining window
       for(int i=k;i<n;i++){
           
          //remove the first element from the previous element 
          mp[arr[i-k]]--; // remove kr diya 
          
          
            if(mp[arr[i-k]] == 0){
              mp.erase(arr[i-k]);
            }
          
          // Add the last element in current element
          mp[arr[i]]++;
          
          ans.push_back(mp.size());
          
          
       }
       
       return ans;
    }

};