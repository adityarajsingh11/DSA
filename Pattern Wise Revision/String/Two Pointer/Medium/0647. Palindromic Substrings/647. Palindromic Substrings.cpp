// Leetcode 

class Solution {
public:
    int countSubstrings(string s) {

        // solve kar sakte hain using Expand Around Center technique.

        int n = s.size();
        int count = 0;

        for (int center = 0; center < 2 * n - 1; center++) {
            int left = center / 2;
            int right = left + center % 2;

            while (left >= 0 && right < n && s[left] == s[right]) {
                count++;
                left--;
                right++;
            }
        }
        return count;
        
    }
};

------------------------------------------------------------------------------------------------------------------------------------

// GFG 

class Solution {
  public:
    int countPS(string &s) {
        // code here
        // solve kar sakte hain using Expand Around Center technique.

        int n = s.size();
        int count = 0;

        for (int center = 0; center < 2 * n - 1; center++) {
            int left = center / 2;
            int right = left + center % 2;

            while (left >= 0 && right < n && s[left] == s[right]) {
                
                // Count only if length >= 2
                if (right - left + 1 >= 2){  // esa gfg ka question m bola h
                    count++;
                }    
                left--;
                right++;
            }
        }
        return count;
    }
};