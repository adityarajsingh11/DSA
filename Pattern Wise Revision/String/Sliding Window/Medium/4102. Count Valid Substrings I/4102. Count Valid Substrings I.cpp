// Method 1 : TLE 

class Solution {
public:
    long long countValidSubstrings(string s) {
        int n = s.length();
        long long count = 0;

        for (int i = 0; i < n; i++) {
            for (int len = 1; len <= n - i; len++) {

                string sub = s.substr(i, len);

                if (sub.find("abc") == string::npos) {
                    count++;
                }
            }
        }

        return count;
    }
};

-------------------------------------------------------------------------------------

// Method 2 : Sliding Window

class Solution {
public:
    long long countValidSubstrings(string s) {
        int n = s.length();

        int left = 0;
        long long count = 0;

        for (int right = 0; right < n; right++) {

            // Check whether the current window ends with "abc"
            if (right >= 2 && s[right - 2] == 'a' && s[right - 1] == 'b' && s[right] == 'c') {

                left = right - 1;
            }

            count += right - left + 1;
        }

        return count;
    }
};