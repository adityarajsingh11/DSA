class Solution {
public:
    vector<string> assignUmbrella(vector<int>& rain) {

        int n = rain.size();

        vector<string> ans;

        int alice = 0;
        int bob = 0;

        for(int i = 0; i < n; i++) {

            if(rain[i] == 0) {
                ans.push_back("None");
            }

            else if(i < n-1 && rain[i+1] == 1 && alice <= bob) {

                ans.push_back("Alice");
                alice++;
            }

            else {
                ans.push_back("Bob");
                bob++;
            }
        }

        return ans;
    }
};