// Metod 1

class Solution {
public:
    string removeDuplicates(string s) {
        int n = s.size();
        string ans = "";

        for (int i = 0; i < n; i++) {
            if (!ans.empty() && ans.back() == s[i]) {
                ans.pop_back();   // duplicate mila tho remove
            } else {
                ans.push_back(s[i]);  // otherwise add
            }
        }

        return ans;
    }
};

------------------------------------------------------------------------------

// Method 2 

class Solution {
public:
    string removeDuplicates(string s) {
        int n = s.size();

        // iterate through string, remove adjacent equal chars
        for (int i = 0; i < n - 1; ++i) {
            if (s[i] == s[i+1]) {
                // erase the adjacent pair starting at i
                s.erase(i, 2);
                n = s.size();                // update size
                
                i = max(-1, i - 2);  // next iteration i++ => resumes at correct spot (resumes at 0)
            }
        }
        return s;
    }
};

------------------------------------------------------------------------------
// GFG Solution

class Solution {
  public:
    string removePair(string &s) {
        // code here
        int n = s.size();

        // iterate through string, remove adjacent equal chars
        for (int i = 0; i < n - 1; ++i) {
            if (s[i] == s[i+1]) {
                // erase the adjacent pair starting at i
                s.erase(i, 2);
                n = s.size();                // update size

                i = max(-1, i - 2);  // next iteration i++ => resumes at correct spot (resumes at 0)
            }
        }
        
        if(s.empty()){
            return "-1";
        }
        return s;
    }
};
