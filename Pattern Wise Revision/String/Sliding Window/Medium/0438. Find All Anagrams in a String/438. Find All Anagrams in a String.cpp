// Leetcode 


class Solution {
public:

    bool isAnagram(vector<int>& phash, vector<int>& shash) {
        for (int i = 0; i < 26; i++) {
            if (phash[i] != shash[i]) {
                return false;
            }
        }
        return true;
    }

    vector<int> findAnagrams(string s, string p){

        vector<int> ans;

        if (s.size() < p.size())
        return ans;

        vector<int> phash(26, 0), shash(26, 0);
        int window = p.size();

        // Count characters in p
        for(int i=0;i<window;i++) {
            phash[p[i] - 'a']++;
        }

        for(int i = 0; i < s.size(); i++){
            // add current character
            shash[s[i] - 'a']++;

            // remove leftmost when window exceeds
            if(i >= window){
                shash[s[i - window] - 'a']--;
            }

            // check if current window matches
            if (isAnagram(phash, shash)) {
                ans.push_back(i - window + 1);
            }
        }
        return ans;
    }
};


-------------------------------------------------------------------------------------------

// GFG

class Solution {
  public:
    
    bool isAnagram(vector<int>& phash, vector<int>& shash) {
        
        for (int i = 0; i < 26; i++) {
            if (phash[i] != shash[i]) {
                return false;
            }
        }
        return true;
    }
        
    int search(string &pat, string &txt) {
        // code here
        
        vector<int> ans;
        
        // s = txt
        // p = pat

        if (txt.size() < pat.size())
        return 0;

        vector<int> phash(26, 0), shash(26, 0);
        int window = pat.size();

        // Count characters in p
        for(int i=0;i<window;i++) {
            phash[pat[i] - 'a']++;
        }

        for(int i = 0; i < txt.size(); i++){
            // add current character
            shash[txt[i] - 'a']++;

            // remove leftmost when window exceeds
            if(i >= window){
                shash[txt[i - window] - 'a']--;
            }

            // check if current window matches
            if (isAnagram(phash, shash)) {
                ans.push_back(i - window + 1);
            }
        }
        
        return ans.size();

    }
};