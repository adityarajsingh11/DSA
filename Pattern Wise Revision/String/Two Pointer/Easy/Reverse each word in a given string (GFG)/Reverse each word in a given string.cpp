class Solution {
public:
    string reverseWords(string &s) {

        int n = s.size();
        string ans = "";

        int start = 0;

        while (start < n) {

            // Leading aur multiple spaces skip karo
            while (start < n && s[start] == ' ')
                start++;

            // Agar string khatam ho gayi
            if (start >= n)
                break;

            int end = start;

            // Current word ka end dhundo
            while (end < n && s[end] != ' ')
                end++;

            // Current word reverse karo
            int left = start;
            int right = end - 1;

            while (left < right) {
                swap(s[left], s[right]);
                left++;
                right--;
            }

            // First word ke alawa ek space add karo
            
            if (!ans.empty()) // agr ans empty nhi h tho space add kr do
                ans += " ";

            // Reversed word answer me add karo
            for(int i = start; i < end; i++) {
                ans += s[i];
            }

            // Next word par jao
            start = end + 1;
        }

        return ans;
    }
};