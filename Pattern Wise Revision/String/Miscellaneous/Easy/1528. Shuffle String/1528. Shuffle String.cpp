class Solution {
public:
    string restoreString(string s, vector<int>& indices) {

        int n = s.size();
        string ans;  
        
        ans.resize(n);  // ab ans ki length fix ho gayi n characters ki (sab '\0' se bhare honge)

        for (int i = 0; i < n; i++) {
            ans[indices[i]] = s[i];  // ab safe hai assign karna
        }
        return ans;
    }
};
