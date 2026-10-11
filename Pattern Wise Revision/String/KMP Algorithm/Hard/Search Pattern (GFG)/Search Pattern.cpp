class Solution {
  public:
  
   void lpsfind(vector<int>& lps, string s) {
       
        int prefix = 0, suffix = 1;
        
        while (suffix < s.size()) {
            if (s[prefix] == s[suffix]) {
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            } else {
                if (prefix == 0) {
                    lps[suffix] = 0;
                    suffix++;
                } else {
                    prefix = lps[prefix - 1]; // prefix ko pichle match par le jao
                }
            }
        }
    }
    
    vector<int> search(string &pat, string &txt) {
        // code here
        
        vector<int> ans;  // for storing the starting index
        
        int n = txt.size();
        int m = pat.size();  //jikommatch krna h uska lps array banana h 
        
        if (m == 0 || n < m) 
        return ans;

        vector<int> lps(m, 0);
        lpsfind(lps, pat);

        int first = 0, second = 0;

        while (first < n) {
            
            if (txt[first] == pat[second]) {
                first++;
                second++;
            } 
            
            else {
                
                if (second == 0) {
                    first++;
                } 
                
                else {
                    second = lps[second - 1];
                }
            }

            // Match found
            if (second == m) {
                
                ans.push_back(first - second); // match ka start index
                
                second = lps[second - 1];      // continue search
            }
        }

        return ans;
        
    }
};