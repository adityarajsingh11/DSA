class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        int n = strs.size();
        string ans = "";

        // traversing the first string 
        for(int i=0;i<strs[0].size();i++){
            char ch = strs[0][i];

            bool match = true;

            // for comparing the ch with the rest of the string
            for(int j=1;j<n;j++){  // 1st index se check start krna h
                // not match
                if(i >= strs[j].size() || ch != strs[j][i]){  // to avoid the segmentation fault 
                    match = false;
                    break;
                }
            }
            if(match == true){
                ans.push_back(ch);
            }
            else{
                break;
            }

        }
        return ans;
    }
};