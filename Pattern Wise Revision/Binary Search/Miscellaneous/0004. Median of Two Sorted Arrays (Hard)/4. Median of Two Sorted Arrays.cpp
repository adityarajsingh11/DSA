// Using Two Pointer and Sorting 

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();
        vector<int> ans;  

        int i = 0, j = 0;

        // Merge both arrays
        while (i < n && j < m) {
            if (nums1[i] < nums2[j]) {
                ans.push_back(nums1[i]);
                i++;
            } else {
                ans.push_back(nums2[j]);
                j++;
            }
        }

        // Copy remaining elements
        while (i < n) {
            ans.push_back(nums1[i]);
            i++;
        }

        while (j < m) {
            ans.push_back(nums2[j]);
            j++;
        }

        int size = ans.size();

        // Find median
        if (size % 2 == 1) {
            return ans[size / 2];
        } else {
            return (ans[size / 2] + ans[size / 2 - 1]) / 2.0;
        }
    }
};

// Yeh wala easy h

-------------------------------------------------------------------------------------------------------------

// Using Binary Search (Striever Solution )
// Muhje samaj nahi aaya ye solution
// Hard

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {

        int n1 = nums1.size();
        int n2 = nums2.size();

        if(n1 > n2) 
        return findMedianSortedArrays(nums2, nums1);   //  Ensure 'nums1' is the smaller array

        int low = 0, high = n1;
        int n = n1 + n2;
        
        int left = (n1+n2+1)/2;

        while(low <= high) {
            int mid1 = (low + high) >> 1;           // Partition for nums1[]
            int mid2 = left - mid1;           // Partition for nums2[]

            int l1 = INT_MIN, l2 = INT_MIN;
            int r1 = INT_MAX, r2 = INT_MAX;

            if (mid1 < n1) 
            r1 = nums1[mid1];

            if (mid2 < n2) 
            r2 = nums2[mid2];

            if (mid1 - 1 >= 0) 
            l1 = nums1[mid1 - 1];

            if (mid2 - 1 >= 0) 
            l2 = nums2[mid2 - 1];


            if (l1 <= r2 && l2 <= r1) {            //  Valid partition found
                if (n % 2 == 1) 
                    return max(l1, l2);            // odd length
                else 
                    return ((double)(max(l1, l2) + min(r1, r2)) / 2.0);  // even length
            } 
            else if (l1 > r2) {
                high = mid1 - 1;                   // move left
            } 
            else {
                low = mid1 + 1;                    // move right
            }
        }
        return 0.0;   // should not reach here
    }
};