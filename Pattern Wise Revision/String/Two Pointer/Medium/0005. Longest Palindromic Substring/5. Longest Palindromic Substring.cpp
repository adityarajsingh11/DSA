class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        if(n == 0) return "";
        
        int start = 0, maxLen = 1; // ek tho shuruaat m hoga hi

        for(int i = 0; i < n; i++) {
            // Odd length  expand from (i-1, i+1)
            int left = i-1, right = i+1;
            while(left >= 0 && right < n && s[left] == s[right]) {
                if(right - left + 1 > maxLen) {
                    maxLen = right - left + 1;
                    start = left;
                }
                left--;
                right++;
            }

            // Even length expand from (i, i+1)
            left = i, right = i+1;
            while(left >= 0 && right < n && s[left] == s[right]) {
                if(right - left + 1 > maxLen) {
                    maxLen = right - left + 1;
                    start = left;
                }
                left--;
                right++;
            }
        }
        return s.substr(start, maxLen);

        
    }
};