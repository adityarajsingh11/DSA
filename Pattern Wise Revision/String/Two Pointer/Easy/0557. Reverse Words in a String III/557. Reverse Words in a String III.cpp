class Solution {
public:
    string reverseWords(string s) {
        int n = s.size();

        int start = 0;

        while(start < n){

            int end = start;

            // Word ka end dhundo
            while(end < n && s[end] != ' '){
                end++;
            }

            //Word reverse kro
            int left = start;
            int right = end-1;

            while(left < right){
                swap(s[left],s[right]);
                left++;
                right--;
            }

            // Next word
            start = end + 1;
        }

        return s;
    }
};