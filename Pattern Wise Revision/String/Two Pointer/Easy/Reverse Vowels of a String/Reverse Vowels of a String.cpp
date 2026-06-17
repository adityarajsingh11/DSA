class Solution {
public:

    bool isVowel(char ch)
    {
        return ch == 'A' || ch == 'E' || ch == 'I' ||
               ch == 'O' || ch == 'U' ||
               ch == 'a' || ch == 'e' || ch == 'i' ||
               ch == 'o' || ch == 'u';
    }

    string reverseVowels(string s) {

        int start = 0;
        int end = s.size() - 1;

        while(start < end)
        {
            while(start < end && !isVowel(s[start]))
            {
                start++;
            }

            while(start < end && !isVowel(s[end]))
            {
                end--;
            }

            swap(s[start], s[end]);

            start++;
            end--;
        }

        return s;
    }
};