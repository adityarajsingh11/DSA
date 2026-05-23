Input: arr[] = [5, 20, 3, 2, 5, 80], x = 78
Output: true
Explanation: Pair (2, 80) have an absolute difference of 78.


class Solution {
  public:
    bool findPair(vector<int> &arr, int x) {
        int n = arr.size();
        sort(arr.begin(), arr.end());
        
        int start = 0, end = 1; // end always ahead of start
        
        while (start < n && end < n) {
            if (start != end && arr[end] - arr[start] == x) {
                return true;
            }
            else if (arr[end] - arr[start] < x) {
                end++;   // difference badhane ke liye
            }
            else {
                start++; // difference kam karne ke liye
            }
        }
        return false;
    }
};




