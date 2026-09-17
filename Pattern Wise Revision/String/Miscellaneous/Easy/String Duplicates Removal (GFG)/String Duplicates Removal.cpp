// Method 1 -- 


class Solution {
  public:
    string removeDuplicates(string &s) {
        string ans = "";
        
        for(int i = 0; i < s.size(); i++) {
            bool found = false;   // count how many times s[i] found in ans
            
            for(int j = 0; j < ans.size(); j++) {
                if(ans[j] == s[i]) {
                    found = true;
                }
            }
            
            // agar count == 0 hai matlab duplicate nahi mila
            if(found == false) {
                ans += s[i];
            }
        }
        
        return ans;
    }
};

------------------------------------------------------

// Method 2 -- O(n) time and O(n) space

class Solution {
public:
    string removeDuplicates(string &s) {
        string ans = "";
        bool visited[256] = {false};

        for(int i = 0; i < s.size(); i++) {
            if(!visited[s[i]]) {
                ans += s[i];
                visited[s[i]] = true;
            }
        }

        return ans;
    }
};