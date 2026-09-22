class Solution {
public:
    string sortSentence(string s) {

        int n = s.size();

        vector<string>ans(10); // max 10 word hi rahenge
        string temp = ""; 

        int count=0; // check karega kitne word rahenge 
        int index = 0;

        while(index < n){
            if(s[index] == ' '){
                int pos = temp[temp.size()-1]-'0';
                temp.pop_back();
                ans[pos] = temp;
                temp.clear();
                count++;
                index++;
            }
            else{
                temp = temp + s[index];
                index++;
            }

        }

        // last word handle (kyunki uske baad space nahi aayega)
        if (!temp.empty()) {
            int pos = temp.back() - '0';
            temp.pop_back();
            ans[pos] = temp;
            count++;
            
        }



        string result = "";
        for(int i=1;i<=count;i++){ // ans vector m 1 se store hua tha 
            result = result + ans[i];
            result = result + ' ';
        }
        result.pop_back(); // last wala se space ko hatane ke liye 
        return result;
        
    }
};