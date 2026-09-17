class Solution {
public:
    int lengthOfLastWord(string s) {
        int n = s.size();

        reverse(s.begin(), s.end()); // reverse string

        int index = 0;

        // Step 1: skip spaces (jo end me the)
        while (index < n && s[index] == ' ') { // agr starting m space aa gya then index uspar rakhna h index = 1 ho gya 
            index++;
        }

        // Step 2: collect the first word (originally last word)
        string word = "";

        while (index < n && s[index] != ' ') {
            word += s[index];
            index++;
        }

        return word.length();
    }
};


----------------------------------------------------

// Approach 2: without using extra space and without reversing the string


class Solution {
public:
    int lengthOfLastWord(string s) {

        int i = s.size() - 1;

        // Skip trailing spaces
        while(i >= 0 && s[i] == ' ')
            i--;

        int count = 0;

        // Count last word
        while(i >= 0 && s[i] != ' ') {
            count++;
            i--;
        }

        return count;
    }
};
