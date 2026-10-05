class Solution {
public:
    

    string intToRoman(int num) {

        // Roman symbols and their values
        vector<pair<int,string>> symbols = {
            {1000, "M"},  // index 0
            {900,  "CM"}, // index 1
            {500,  "D"},   // index 2
            {400,  "CD"},   // index 3
            {100,  "C"},    // index 4
            {90,   "XC"},   // index 5
            {50,   "L"},   // index 6
            {40,   "XL"},   // index 7
            {10,   "X"},    // index 8
            {9,    "IX"},    // index 9
            {5,    "V"},     // index 10
            {4,    "IV"},   // index 11
            {1,    "I"}   // index 12
        };

        string ans = "";
        int n = symbols.size();

        for(int i = 0; i < n; i++){
            while(num >= symbols[i].first){
                ans += symbols[i].second;
                num -= symbols[i].first;
            }
        }
        return ans;
    }
};