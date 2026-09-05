class Solution {
public:
    vector<string> commonChars(vector<string>& words) {

        vector<string> ans;

        // First word ki frequency
        vector<int> common(26,0);


        for(int i=0;i<words[0].size();i++){
            common[words[0][i] - 'a']++;
        }

        // Baki saare words
        for(int i=1;i<words.size();i++){

            vector<int> freq(26,0);

            // current word ki frequency
            for(int j=0;j<words[i].size();j++){
                freq[words[i][j] - 'a']++;
            }

            // mini frequency rakho from common and freq
            for(int j=0;j<26;j++){
                common[j] = min(common[j],freq[j]);
            }
        }

        // answer create kro from freq stored in common at last m 
        for (int i = 0; i < 26; i++) {

            for (int j = 0; j < common[i]; j++) {
                ans.push_back(string(1, 'a' + i));
            }
        }

        return ans;
        
    }
};