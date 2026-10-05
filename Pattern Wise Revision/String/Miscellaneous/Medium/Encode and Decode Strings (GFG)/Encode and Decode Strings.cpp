class Solution {
public:
    // Encode
    string encode(vector<string>& strs) {
        string res = "";
        for (int i = 0; i < strs.size(); i++) {
            for (int j = 0; j < strs[i].size(); j++) {
                res += strs[i][j];
            }
            res += '@'; // word end marker mtlb word khtm hoga pta chalega 
        }
        return res;
    }

    // Decode
    vector<string> decode(string& s) {
        
        vector<string> res;
        
        string word = "";
        for (int i = 0; i < s.size(); i++) {
            
            if (s[i] == '@') {
                res.push_back(word);
                word = ""; // reset for next word
            } else {
                word += s[i];  // idar word m char add ho rha h jab tak @ nhi aata
            }
        }
        return res;
    }
};
