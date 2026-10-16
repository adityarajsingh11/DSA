class Solution {
public:
    vector<int> sentenceWord(string& text) {
        int n = text.size();

        int wordCount = 0;
        int sentenceCount = 0;

        bool inWord = false;
        bool inPunctuation = false;
        bool hasWord = false;

        for (int i = 0; i < n; i++) {
            char c = text[i];

            // Count words
            if ((c >= 'a' && c <= 'z') ||
                (c >= 'A' && c <= 'Z')) {
                inWord = true;
                hasWord = true;
            } else {
                if (inWord) {
                    wordCount++;
                    inWord = false;
                }
            }

            // Count sentences only if the sentence has a word
            if (c == '.' || c == '?' || c == '!') {
                if (!inPunctuation && hasWord) {
                    sentenceCount++;
                    hasWord = false;
                }
                inPunctuation = true;
            } else {
                inPunctuation = false;
            }
        }

        // Count the last word
        if (inWord) {
            wordCount++;
        }

        // Count the last sentence if it has words but no ending punctuation
        if (hasWord) {
            sentenceCount++;
        }

        return {sentenceCount, wordCount};
    }
};