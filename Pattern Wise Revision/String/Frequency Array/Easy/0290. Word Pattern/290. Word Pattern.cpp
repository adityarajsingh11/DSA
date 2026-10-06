class Solution {
public:

    // Helper function to split string s into words
    vector<string> splitWords(const string &s) {

        vector<string> words;
        string word = "";

        for (int i = 0;i<s.size();i++){
            if (s[i] != ' ') {
                word += s[i];
            } 

            else {
                if (!word.empty()) {
                    words.push_back(word);
                    word = "";
                }
            }
        }

        if(!word.empty()) { // add the last word 
            words.push_back(word);
        }
        
        return words;
    }
                           

    bool wordPattern(string pattern, string s) {

         // Step 1:  phele Split kro  s into words and store into list type
        vector<string> words = splitWords(s);

        // Step 2: Check if pattern length matches number of words
        if (pattern.size() != words.size()) 
            return false;

        // Step 3: Maintain bijection using two maps
        unordered_map<char, string> mapP; // pattern -> word
        unordered_map<string, char> mapW; // word -> pattern

        for (int i = 0; i < pattern.size(); i++) {
            char c = pattern[i];
            string w = words[i];

            if (mapP.find(c) == mapP.end() && mapW.find(w) == mapW.end()) {  // agar letter map m phele se exist nhi krte h then
                mapP[c] = w;
                mapW[w] = c;
            } 
            else { // agr exist krte h then check consistency
                if (mapP[c] != w || mapW[w] != c)
                    return false;
            }
        }

        return true;
    }
};