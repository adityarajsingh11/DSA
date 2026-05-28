class Solution {
public:
    int numberOfSpecialChars(string word) {

        vector<int> lower(26, 0);
        vector<int> upper(26, 0);

    
        for(int i = 0; i < word.length(); i++)
        {
            // lowercase
            if(islower(word[i]))
            {
                lower[word[i] - 'a']++;
            }

            // uppercase
            else if(isupper(word[i]))
            {
                upper[word[i] - 'A']++;
            }
        }

        int count = 0;

        // Check matching pairs
        for(int i = 0; i < 26; i++)
        {
            if(lower[i] > 0 && upper[i] > 0)
            {
                count++;
            }
        }

        return count;
    }
};