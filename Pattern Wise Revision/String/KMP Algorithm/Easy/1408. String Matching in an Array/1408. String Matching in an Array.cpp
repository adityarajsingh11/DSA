// Method 1 - Brute Force

class Solution {
public:
    vector<string> stringMatching(vector<string>& words) {
        int n = words.size();

        vector<string> ans;

        for(int i=0;i<n;i++){

            for(int j=0;j<n;j++){

                if(i != j && words[j].find(words[i]) < words[j].size()){
                    ans.push_back(words[i]);
                    break;
                }

            }
        }

        return ans;
    }
};

--------------------------------------------------------------------------------------------------------------------------------

// Method 2 - KMP

class Solution {
public:

    // Build LPS array
    vector<int> getLPS(string &s) {
        int n = s.size();
        vector<int> lps(n, 0);

        int prefix = 0;
        int suffix = 1;

        while (suffix < n) {
            if (s[prefix] == s[suffix]) {
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            }
            else {
                if (prefix == 0) {
                    lps[suffix] = 0;
                    suffix++;
                }
                else {
                    prefix = lps[prefix - 1];
                }
            }
        }

        return lps;
    }

    // Search pattern using KMP
    bool isSubstring(string &pat, string &txt, vector<int> &lps) {
        int i = 0, j = 0;

        while (i < txt.size()) {
            if (txt[i] == pat[j]) {
                i++;
                j++;

                if (j == pat.size())
                    return true;
            }
            else {
                if (j > 0)
                    j = lps[j - 1];
                else
                    i++;
            }
        }

        return false;
    }

    vector<string> stringMatching(vector<string>& words) {
        vector<string> ans;
        int n = words.size();

        for (int i = 0; i < n; i++) {
            vector<int> lps = getLPS(words[i]);

            for (int j = 0; j < n; j++) {
                if (i == j)
                    continue;

                if (words[i].size() <= words[j].size() &&
                    isSubstring(words[i], words[j], lps)) {
                    ans.push_back(words[i]);
                    break;
                }
            }
        }

        return ans;
    }
};


