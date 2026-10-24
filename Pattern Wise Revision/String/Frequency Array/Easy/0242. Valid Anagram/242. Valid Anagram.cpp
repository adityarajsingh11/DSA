class Solution {
public:
    bool isAnagram(string s, string t) {
        
        // initial condition 
        if(s.size() != t.size())
            return false;

        // create two array of 26 size 
        vector<int>freqS(26,0);
        vector<int>freqT(26,0);

        for(int i=0;i<s.size();i++){
            freqS[s[i]-'a']++;
        }

        for(int i=0;i<t.size();i++){
            freqT[t[i]-'a']++;   //  ab freqT update karna hai
        }

        for(int i=0;i<26;i++){
            if(freqS[i] != freqT[i])   //  semicolon hata diya
                return false;
        }

        return true;
    }
};


----------------------------------------------------------------------------------------------------------

class Solution {
public:
    bool isAnagram(string s, string t) {
        
        // initial condition 
        if(s.size() != t.size())
            return false;

        // create  array of 26 size 
        vector<int>freq(26,0);
        

        for(int i=0;i<s.size();i++){
            freq[s[i]-'a']++;
        }

        for(int i=0;i<t.size();i++){
            freq[t[i]-'a']--;   
        }

        for(int i=0;i<256;i++){
            if(freq[i] != 0)   
                return false;
        }

        return true;
    }
};