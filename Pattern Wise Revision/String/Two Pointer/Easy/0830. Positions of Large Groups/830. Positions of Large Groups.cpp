class Solution {
public:
    vector<vector<int>> largeGroupPositions(string s) {

        vector<vector<int>> ans;

        int n = s.size();
        int i = 0;

        while(i < n) {

            int j = i;

            // Same characters ko count karo
            while(j < n && s[j] == s[i]) {
                j++;
            }

            // Group ka size = j - i
            if(j - i >= 3) {
                ans.push_back({i, j - 1});
            }

            // Next group par jao
            i = j;
        }

        return ans;
    }
};