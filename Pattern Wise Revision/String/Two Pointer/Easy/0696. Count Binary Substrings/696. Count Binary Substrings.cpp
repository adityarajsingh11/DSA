class Solution {
public:
    int countBinarySubstrings(string s) {

        int prev = 0;   // pichle group ki length
        int curr = 1;   // current group ki length
        int ans = 0;

        
        for(int i = 1; i < s.size(); i++) {

            // same character hai to current group badhao
            if(s[i] == s[i - 1]) {
                curr++;
            }
            else {
                // group change hua, answer add karo
                ans += min(prev, curr);

                // current group ko previous banao
                prev = curr;

                // naya group start
                curr = 1;
            }
        }

        // last group ka contribution add karo
        ans += min(prev, curr);

        return ans;
    }
};