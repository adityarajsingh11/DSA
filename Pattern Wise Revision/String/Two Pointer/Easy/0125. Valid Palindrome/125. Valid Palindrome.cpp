class Solution {
public:
    bool isPalindrome(string s) {
        int n = s.size();
        int start = 0, end = n - 1;

        while (start < end) {
            // skip non-alphanumeric wale sab
            while (start < end && !isalnum(s[start])) start++;
            while (start < end && !isalnum(s[end])) end--;

            // compare after converting to lowercase 
            if (tolower(s[start]) != tolower(s[end])) {
                return false;
            }
            start++;
            end--;
        }
        return true;
    }
};
