// Brute force approach : O(n^2)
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


// optimized approach : O(N)

class Solution {
public:

    void lpsfind(vector<int>& lps, string s){

        int prefix = 0;
        int suffix = 1;

        while(suffix < s.size()){

            if(s[prefix] == s[suffix]){
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            }
            else{

                if(prefix == 0){
                    lps[suffix] = 0;
                    suffix++;
                }
                else{
                    prefix = lps[prefix - 1];
                }
            }
        }
    }

    bool rotateString(string s, string goal) {

        // Length should be same
        if(s.size() != goal.size())
            return false;

        // Double the string
        string text = s + s;

        // Build LPS of goal
        vector<int> lps(goal.size(), 0);
        lpsfind(lps, goal);

        int first = 0;   // text pointer
        int second = 0;  // goal pointer

        while(first < text.size()){

            if(text[first] == goal[second]){
                first++;
                second++;
            }
            else{

                if(second == 0){
                    first++;
                }
                else{
                    second = lps[second - 1];
                }
            }

            // Goal found
            if(second == goal.size()){
                return true;
            }
        }

        return false;
    }
};