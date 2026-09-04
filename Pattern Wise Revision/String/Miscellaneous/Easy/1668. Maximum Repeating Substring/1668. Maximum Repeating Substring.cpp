class Solution {
public:
    int maxRepeating(string sequence, string word) {

        string repeated = "";
        int count = 0;

        while (true) {

            repeated += word;

            if (sequence.find(repeated) == string::npos)
                break;

            count++;
        }

        return count;
    }
};