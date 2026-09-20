class Solution {
public:
    bool checkIfPangram(string sentence) {

        vector<bool>alpha(26,0);
        
        for(int i=0;i<sentence.size();i++){
            alpha[sentence[i]-'a'] = true;   // no need to check isalpha it check in gfg
            
        }
        
        for(int i=0;i<26;i++){
            if(alpha[i] == false)
            return 0;
        }
        
        return true;
    }
};

------------------------------------------------------------------

// GFG Solution

class Solution {
  public:
    bool checkPangram(string& s) {
        
        vector<bool> alpha(26, false);

        for (int i = 0; i < s.size(); i++) {
            char ch = s[i];
            
            // Lowercase bana lo
            if (isalpha(ch)) {
                ch = tolower(ch);
                alpha[ch - 'a'] = true;
            }
        }

        // ab check karenge ki har letter a-z mila ya nahi
        for (int i = 0; i < 26; i++) {
            if (alpha[i] == false) 
                return false;
        }
        
        return true;
    }
};
