// without extra space

class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        
        int idx = m+n-1;  // it points to the last index 

        int i=m-1; // iterate through nums1
        int j = n-1;  // iterate through nums2

        while(i>=0 && j>=0){
            if(nums1[i] > nums2[j]){
                nums1[idx] = nums1[i];
                idx--;
                i--;
            }
            else{
                nums1[idx] = nums2[j];
                idx--;
                j--;
            }
        }

        // agr j < 0 then kuch krne ki jarurat nhi h becoz nums1 m already sorted form m hai aur already wo store h 

        // but if i < 0 hua  tho nums2 ke element ko copy krna h nums1 m 
        while(j>=0){
            nums1[idx] = nums2[j];
            idx--;
            j--;
        }
    }
};


------------------------------------------------------------------------------------------------------

// GFG wala solution ek extra array use kiya h upar wala bhi ese kr skte h 

class Solution {
  public:
    void mergeArrays(vector<int>& a, vector<int>& b) {
        vector<int> ans;

        // Merge both arrays
        for (int i = 0; i < a.size(); i++) {
            ans.push_back(a[i]);
        }
        for (int i = 0; i < b.size(); i++) {
            ans.push_back(b[i]);
        }

        // Sort the merged array
        sort(ans.begin(), ans.end());

        int n = a.size();
        int m = b.size();

        // Fill back into a and b properly
        for (int i = 0; i < n; i++) {
            a[i] = ans[i];
        }
        for (int j = 0; j < m; j++) {
            b[j] = ans[n + j];
        }
    }
};

