// Brute Force Approach

class Solution {
public:
    int characterReplacement(string s, int k) {
        int n = s.size();
        int maxlen = 0;

        for (int i = 0; i < n; i++) {
            vector<int> hash(26, 0);  // har i ke liye naya freq
            int maxfreq = 0;

            for (int j = i; j < n; j++) {
                hash[s[j] - 'A']++;   // character ka freq update
                maxfreq = max(maxfreq, hash[s[j] - 'A']);  

                int windowSize = j - i + 1;
                int changes = windowSize - maxfreq;

                if (changes <= k) {
                    maxlen = max(maxlen, windowSize);
                } else {
                    break; // agar k se jyada changes chahiye, toh aur bada window useless
                }
            }
        }
        return maxlen;
    }
};



--------------------------------------------------------------------------------------------------------------------

// Optimized Approach (Sliding Window)

class Solution {
public:
    int characterReplacement(string s, int k) {
        
        vector<int> freq(26, 0);   // frequency array
        int left = 0, maxFreq = 0, maxLen = 0;

        for (int right = 0; right < s.size(); right++) {
            freq[s[right] - 'A']++;  

            // Update max frequency char count
            maxFreq = max(maxFreq, freq[s[right] - 'A']);

            // Window size = right - left + 1
            // If changes required > k, shrink window
            while ((right - left + 1) - maxFreq > k) {
                freq[s[left] - 'A']--;
                left++;
            }

            // Update answer
            maxLen = max(maxLen, right - left + 1);
        }
        return maxLen;
    }
};
