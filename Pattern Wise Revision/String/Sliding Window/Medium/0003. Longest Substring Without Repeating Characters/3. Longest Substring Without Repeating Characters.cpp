class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        
        vector<bool>count(256,0);

        int first=0 ,second=0;
        int len = 0;
       
       while(second < s.size()){
            while(count[s[second]]){ // agar repeat ro rha h then aage s ksm karenge
                count[s[first]] = 0;
                first++;
            }
            count[s[second]] = 1;  // agar repetion se bahar aaya then mark 1  second abbi jispar h
            len = max(len,second-first+1);
            second++; 

        }
        return len;
    }
};