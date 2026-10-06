// User function template for C++

class Solution {
  public:
    string removeUtil(string &s) {
        // code here
       bool changed = true; // initially 
       
        while (changed) {
            
            changed = false;
            string result = "";
            
            for (int i = 0; i < s.size(); i++) {
                if (i < s.size()-1 && s[i] == s[i+1]) {
                    // skip both duplicates
                    changed = true;
                    while (i < s.size()-1 && s[i] == s[i+1]) {
                        i++;  // skip all duplicates of this char
                    }
                } else {
                    result.push_back(s[i]);
                }
            }
            s = result; // update s for next round
        }
        return s;
    }
};