class Solution {
public:
    int removePalindromeSub(string s) {

        int i = 0;
        int j = s.size() - 1;

        // Check whether string is palindrome
        while (i < j) {

            if (s[i] != s[j])
                return 2;

            i++;
            j--;
        }

        return 1;
    }
};