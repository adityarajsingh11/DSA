// Method 1: Count the number of vowels in both halves of the string separately and compare them. 

class Solution {
public:
    bool halvesAreAlike(string s) {

        int mid = s.size() / 2;

        // counting the vowel in both side 

        int countA = 0;
        for(int i=0;i<mid;i++){
            char ch = s[i];
            if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U'){
                countA++;

            }
        }

        int countB = 0;
        for(int i=mid;i<s.size();i++){
            char ch = s[i];
            if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U'){
                countB++;

            }
        }

        return countA == countB;
        
    }
};

--------------------------------------------------------------------------------------------------------------


// Method 2: Count the number of vowels in the first half and subtract the count of vowels in the second half. If the result is zero, then both halves have the same number of vowels.


class Solution {
public:
    bool halvesAreAlike(string s) {

        int mid = s.size() / 2;
        int count = 0;

        for(int i = 0; i < s.size(); i++) {

            char ch = s[i];

            if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {

                if(i < mid)
                    count++;
                else
                    count--;
            }
        }

        return count == 0;
    }
};

notes of this question considering both solution 