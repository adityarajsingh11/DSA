class Solution {
public:
    string decryptMessage(string s) {
        string ans = "";
        int i = 0;

        while (i < s.size()) {
            string word = "";

            // Extract word until '#'
            while(i < s.size() && s[i] != '#') {
                word += s[i];
                i++;
            }

            i++; // Skip '#'

            // Extract key
            int key = 0;

            while(i < s.size() && s[i] != ' ') {
                key = key * 10 + (s[i] - '0');
                i++;
            }

            key = key % 26;  // incase if 27 -> 1 baar krna h 

            // Decrypt the word
            for(int j = 0; j < word.size(); j++) {
                word[j] = 'a' + (word[j] - 'a' - key + 26) % 26;
            }

            // Add space between words
            if (!ans.empty()) {
                ans += " ";
            }

            ans += word;

            i++; // Skip space
        }

        return ans;
    }
};