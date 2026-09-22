class Solution {
public:
    int longestPalindrome(string s) {
        
        vector<int>lower(26,0),upper(26,0);

        for(int i=0;i<s.size();i++){

            if(s[i] >= 'a')
            lower[s[i]-'a']++;

            else
            upper[s[i] -'A']++;

        }

        int count =0;
        bool odd =0; // initially chack karenge odd ke liye 

        for(int i=0;i<26;i++){

            // lowercase letter check for odd and even
            if(lower[i] %2== 0){
                count += lower[i];
            }
            else{
                count = count + lower[i]-1;
                odd = 1; // mtld odd freq present hai
            }
            
            // uppercase letter check for odd and even
            if(upper[i] %2== 0){
                count += upper[i];
            }
            else{
                count = count + upper[i]-1;
                odd = 1; // mtld odd freq present hai
            }
            
        }

        return count + odd; // last m agr odd h then 1 add kr denge count m 
        
    }
};