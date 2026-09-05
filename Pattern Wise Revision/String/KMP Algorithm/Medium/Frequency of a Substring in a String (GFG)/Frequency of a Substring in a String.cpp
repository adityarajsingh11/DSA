// Method 1 - Time Limit Exceeded


class Solution {
  public:
    int countFreq(string &s1, string &s2) {

        int count = 0;

        // Check every possible starting index
        for (int i = 0; i + s2.size() <= s1.size(); i++) {

            int j = 0;

            // Match s2 with s1 starting from index i
            while (j < s2.size() && s1[i + j] == s2[j]) {
                j++;
            }

            // Complete s2 matched
            if (j == s2.size())
                count++;
        }

        return count;
    }
};

-----------------------------------------------------------------------------------------------------------

// Method 2 - KMP Algorithm


class Solution {
  public:
    
    int countFreq(string &s1, string &s2) {
        
        int n = s1.size();
        int m = s2.size();
        
        // Build LPS array for pattern
        vector<int> lps(m, 0);
        
        int len = 0;
        int i = 1;
        
        while (i < m) {
            
            if (s2[i] == s2[len]) {
                lps[i] = len + 1;
                len++;
                i++;
            }
            else {
                if (len != 0) {
                    len = lps[len - 1];
                }
                else {
                    lps[i] = 0;
                    i++;
                }
            }
        }
        
        // Search s2 inside s1
        int count = 0;
        i = 0;
        int j = 0;
        
        while (i < n) {
            
            if (s1[i] == s2[j]) {
                i++;
                j++;
            }
            
            if (j == m) {
                // Complete match found
                count++;
                
                // Move back using LPS for overlapping matches
                j = lps[j - 1];
            }
            else if (i < n && s1[i] != s2[j]) {
                
                if (j != 0) {
                    j = lps[j - 1];
                }
                else {
                    i++;
                }
            }
        }
        
        return count;
    }
};