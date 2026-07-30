class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {

        sort(g.begin(), g.end());
        sort(s.begin(), s.end());

        int i = 0; // Child pointer
        int j = 0; // Cookie pointer

        while(i < g.size() && j < s.size()) {

            if(s[j] >= g[i]) {
                // Cookie satisfies the child
                i++;
                j++;
            }
            else {
                // Cookie too small, try a bigger cookie
                j++;
            }
        }

        return i;   // Number of satisfied children
    }
};