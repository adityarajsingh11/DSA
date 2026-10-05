class Solution {
public:
    string convert(string s, int numRows) {
        // base case 
        if(numRows == 1)  // agar number of row 1 h then return simply string 
        return s;

        string ans = "";
        int jump = (numRows-1)*2;
        for(int i=0;i<numRows;i++){
            for(int j=i;j<s.size();j+=jump){
                ans += s[j];  // simply direct jump eg (4-1)*2 = 6 ka jump

                if(i>0 && i<numRows-1 && (j+jump-2*i)<s.size()){ // bich ke element 
                    ans = ans+s[j+jump-2*i];
                }
            }
        }
        return ans;
    }
};