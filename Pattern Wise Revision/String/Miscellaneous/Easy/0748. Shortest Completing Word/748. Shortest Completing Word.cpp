class Solution {
public:
    string shortestCompletingWord(string licensePlate, vector<string>& words) {

        int required[26] = {0};

        // licensePlate ki frequency
        for(int i = 0; i < licensePlate.size(); i++) {

            char ch = licensePlate[i];

            if(isalpha(ch)) {
                ch = tolower(ch);
                required[ch - 'a']++;
            }
        }

        string ans = "";

        // Har word ko check karo
        for(int i = 0; i < words.size(); i++) {

            int freq[26] = {0};

            for(int j = 0; j < words[i].size(); j++) {
                freq[words[i][j] - 'a']++;
            }

            bool complete = true;

            // Check required frequency
            for(int j = 0; j < 26; j++) {

                if(freq[j] < required[j]) {
                    complete = false;
                    break;
                }
            }

            // Shortest word update
            if(complete) {

                if(ans == "" || words[i].size() < ans.size()) {
                    ans = words[i];
                }
            }
        }

        return ans;
    }
};