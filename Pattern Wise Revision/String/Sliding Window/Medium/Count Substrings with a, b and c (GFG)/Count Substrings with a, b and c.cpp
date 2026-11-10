class Solution {
  public:
    int countSubstring(string &s) {
        // Code here
        
        int n = s.size();

        int freq[3] = {0};

        int left = 0;
        int ans = 0;

        for(int right = 0; right < n; right++) {

            // Add current character
            freq[s[right] - 'a']++;

            // Check whether all a, b, c are present
            while(freq[0] > 0 && freq[1] > 0 && freq[2] > 0) {

                // Count valid substrings
                ans += (n - right);

                // Remove left character
                freq[s[left] - 'a']--;
                left++;
            }
        }

        return ans;
        
    }
};