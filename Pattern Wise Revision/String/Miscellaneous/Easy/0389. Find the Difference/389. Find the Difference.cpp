class Solution {
public:
    char findTheDifference(string s, string t) {
        vector<int> freq(26,0);

        // Count frequency of s
        for(int i=0;i<s.size();i++){
            freq[s[i]-'a']++;
        }

        // Remove freq using t
        for(int i=0;i<t.size();i++){
            freq[t[i] - 'a']--;  // remove freq

            // If frequency becomes negative,
            // this is the extra character
            if(freq[t[i] -'a'] < 0){
                return t[i];
            }
        }

        return ' ';
    }
};