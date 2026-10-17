// Brute Force Approach

class Solution {
  public:
    vector<int> findUnion(vector<int> &arr1, vector<int> &arr2) {
        // code here
         vector<int>ans;
        // Merge both arrays
        for (int i = 0; i < arr1.size(); i++) {
            ans.push_back(arr1[i]);
        }
        for (int i = 0; i < arr2.size(); i++) {
            ans.push_back(arr2[i]);
        }

        // Sort the merged array
        sort(ans.begin(), ans.end());
        
        vector<int> uniqueAns;
        uniqueAns.push_back(ans[0]);
        for (int i = 1; i < ans.size(); i++) {
            if (ans[i] != ans[i - 1]) {
                uniqueAns.push_back(ans[i]);
            }
        }
        return uniqueAns;

    }
};

---------------------------------------------------------------------------------------------------------------------
// Optimized Two Pointer


class Solution {
  public:
    vector<int> findUnion(vector<int> &arr1, vector<int> &arr2) {
        
        vector<int> res;
        int i = 0, j = 0;
        int n = arr1.size(), m = arr2.size();
        
        // Two Pointer Approach time complexity = O(m+n)
        // pechale wale solution ka (m+n)log(m+n) tha 
        while (i < n && j < m) {
            
            if(arr1[i] < arr2[j]) {
                if (res.empty() || res.back() != arr1[i]) 
                    res.push_back(arr1[i]);
                i++;
            } 
            
            else if(arr2[j] < arr1[i]) {
                if (res.empty() || res.back() != arr2[j]) 
                    res.push_back(arr2[j]);
                j++;
            } 
            
            else{ // equal elements
                if (res.empty() || res.back() != arr1[i]) 
                    res.push_back(arr1[i]);
                i++;
                j++;
            }
        }

        while(i < n) {
            if (res.empty() || res.back() != arr1[i]) 
                res.push_back(arr1[i]);
            i++;
        }

        while(j < m) {
            if (res.empty() || res.back() != arr2[j]) 
                res.push_back(arr2[j]);
            j++;
        }

        return res;
    }
};
