class Solution {
  public:
    int minChar(string &s) {
        // code here
        
        string rev = s;
        reverse(rev.begin(),rev.end());
        int size = s.size();
        
        s += '$';
        s += rev;
        
        // longest prefix suffix (lps)
        int n = s.size();  // new size after adding the reverse string 
        vector<int>lps(n,0);
        int prefix=0,suffix =1; // initially 
        while(suffix < n){
            // matched 
            if(s[prefix] == s[suffix]){
                lps[suffix] = prefix+1;
                prefix++;
                suffix++;
            }
            else{  // not matched 
                if(prefix == 0){
                    lps[suffix] = 0;
                    suffix++; // aage chala jata h and again check
                }
                else{
                    prefix = lps[prefix-1];
                }
            }
        }
        
        
        return size - lps[s.size()-1];  // original size - (lps ka last index ki value)
        
    }
};
