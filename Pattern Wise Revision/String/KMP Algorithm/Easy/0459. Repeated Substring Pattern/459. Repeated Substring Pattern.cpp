// Brute Force

class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        int n = s.size();

        for(int len = 1;len <= n/2 ;len++){

            string pattern = s.substr(0,len);
            string temp = "";

            while(temp.size() < n){
                temp += pattern;
            }

            if(temp == s){
                return true;
            }
        }
        return false;
    }
};


Time Complexity: O(n^2)


-----------------------------------------------------------------------------------------------------------

// Method 2 - KMP 

class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        int n = s.size();

        vector<int> lps(n,0);

        int prefix = 0;
        int suffix = 1;

        while(suffix < n){
            if(s[prefix] == s[suffix]){
                lps[suffix] = prefix+1;
                prefix++;
                suffix++;

            }
            else{
                if(prefix == 0){
                    lps[suffix] = 0;
                    suffix++;
                }
                else{
                    prefix = lps[prefix-1];
                }
            }
            
        }

        int len = lps[n-1];

        if(len > 0 && n % (n-len) == 0){
            return true;
        }
        else{
            return false;
        }
    }
};

time complexity: O(n)