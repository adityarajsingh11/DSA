class Solution {
public:
    string reverseWords(string s) {
        int n = s.size();
        string ans = "";

        //step 1: phele Whole string ko reverse krenge
        reverse(s.begin(),s.end());

        //step 2: individual word ko lenge and word m store karenge an then reverse that word
        for(int i=0;i<n;i++){
            string word ="";
            while(i<n && s[i] != ' '){
                word = word + s[i];
                i++;
            }

            reverse(word.begin(),word.end());

            if(word.length() > 0){
                ans = ans + " " + word;
            }

        }
        return ans.substr(1);

        

    }
};