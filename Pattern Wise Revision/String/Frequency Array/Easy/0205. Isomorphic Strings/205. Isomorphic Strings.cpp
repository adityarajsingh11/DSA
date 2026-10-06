class Solution {
public:
    bool isIsomorphic(string s, string t) {

        if(s.size() != t.size()) 
        return false;

        vector<int> mapS(256, -1), mapT(256, -1);

        for(int i = 0; i < s.size(); i++) {
            char c1 = s[i];
            char c2 = t[i];

            // Agar pehli bar mapping ho rahi hai
            if(mapS[c1] == -1 && mapT[c2] == -1) {
                mapS[c1] = c2;
                mapT[c2] = c1;
            } 
            
            // Agar pehle se mapping hai, toh consistency check karo
            else {
                if(mapS[c1] != c2 || mapT[c2] != c1) {  // check the consistency
                    return false;
                }
            }
        }
        return true;
    }
};
