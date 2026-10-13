class Solution {
public:
    string shortestPalindrome(string s) {

        if(s.empty()) 
        return "";

        string rev = s;
        reverse(rev.begin(), rev.end());  // reverse the string 
        string concat = s + '$' + rev;

        int n = concat.size();
        vector<int> lps(n, 0);

        int prefix = 0, suffix = 1;
        while(suffix < n){
            if(concat[prefix] == concat[suffix]){
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            } else {
                if(prefix == 0){
                    lps[suffix] = 0;
                    suffix++;
                } else {
                    prefix = lps[prefix-1];
                }
            }
        }

        int addLen = s.size() - lps[n-1]; // number of chars to add in front
        string add = rev.substr(0, addLen); // characters to add
        return add + s;
    }
};
