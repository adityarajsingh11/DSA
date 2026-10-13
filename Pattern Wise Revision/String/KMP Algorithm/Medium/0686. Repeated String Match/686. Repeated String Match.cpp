class Solution {
public:

    // kmp for matching second in first present or not
    void lpsfind(vector<int> &lps,string s){

        int prefix=0,suffix=1;
        while(suffix < s.size()){
            if(s[prefix]==s[suffix]){
                lps[suffix]=prefix+1;
                prefix++,suffix++;
            }
            else{
                if(prefix==0){
                    lps[suffix]=0;
                    suffix++;
                }
                else{
                    prefix=lps[prefix-1];
                }
            }
        }
    }
    
    int kmpmatch( string haystack,  string needle) {

        // haystack = repeat
        // needle = b


        vector<int> lps(needle.size(), 0);
        lpsfind(lps, needle); // build LPS array for needle

        int first = 0, second = 0;
        
        while (first < haystack.size()) {

            if(needle[second] == haystack[first]) {
                second++;
                first++;
            }

            if(second == needle.size()) {
                // If we have matched the entire needle
                return 1; // Needle found
            }

            if (first < haystack.size() && needle[second] != haystack[first]) {
                if (second == 0) {
                    first++;
                } else {
                    second = lps[second - 1];
                }
            }
        }

        
        return 0; // Needle not found
    } 


    int repeatedStringMatch(string a, string b) {

        if(a==b)
        return 1;

        int repeat =1;
        string temp = a;
        while(temp.size() < b.size()){
            temp += a;
            repeat++;
        }

        // KMP search for the pattern match
        if(kmpmatch(temp,b) == 1)
        return repeat;
        
        // temp+a KMP search for the pattern search
        if(kmpmatch(temp+a,b) == 1)
        return repeat+1;

        return -1;
        
    }
};