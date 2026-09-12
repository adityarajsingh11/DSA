class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        int n = mat.size();         // rows
        int m = mat[0].size();      // cols

        // Step 1: Store elements in map using i+j as key
        map<int, vector<int>> diagonals;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                diagonals[i + j].push_back(mat[i][j]);
            }
        }

        // Step 2: Build result vector with zig-zag pattern
        vector<int> result;
        for (int d = 0; d < diagonals.size(); d++) {
            if (d % 2 == 0) {
               // Even diagonal → traverse ulta
                for (int j = diagonals[d].size() - 1; j >= 0; j--) {
                     result.push_back(diagonals[d][j]);
                }
            } else {
            // Odd diagonal → traverse seedha
               for (int j = 0; j < diagonals[d].size(); j++) {
                    result.push_back(diagonals[d][j]);
                }
            }
        }


        return result;
    }
};
