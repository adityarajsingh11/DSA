class Solution {
public:
    vector<vector<string>> findMismatchedSegments(string s1, string s2) {

        vector<vector<string>> ans;

        int i = 0;
        int j = 0;

        string part1 = "";
        string part2 = "";

        while (i < s1.size() && j < s2.size()) {

            if (s1[i] == s2[j]) {

                // Store previous mismatched segment
                if (!part1.empty() && !part2.empty()) {
                    ans.push_back({part1, part2});
                }

                // Clear for next segment
                part1 = "";
                part2 = "";

                i++;
                j++;
            }
            else {

                part1 += s1[i];
                part2 += s2[j];

                i++;
                j++;
            }
        }

        // Store the last mismatched segment
        if (!part1.empty() && !part2.empty()) {
            ans.push_back({part1, part2});
        }

        return ans;
    }
};