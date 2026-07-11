class Solution {
public:
    bool rotateString(string s, string goal) {

        if(s.size() != goal.size()){
            return false;
        }

        for(int i=0;i<s.size();i++){

            if(s == goal){
                return true;
            } 

            // Rotate the string
            // eg  s = "abcde"
            // s.substr(1) = "bcde"
            // s[0] = a
            // So final , s = "bcdea"
            s = s.substr(1) + s[0];
        }

        return false;
    }
};