class Solution {
  public:
    vector<int> boundaryTraversal(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        vector<int> ans;

        // Step 1: Top row
        for (int j = 0; j < m; j++) {
            ans.push_back(matrix[0][j]);
        }

        // Step 2: Right column
        for (int i = 1; i < n; i++) {
            ans.push_back(matrix[i][m - 1]);
        }

        // Step 3: Bottom row (only if more than 1 row)
        if (n > 1) {
            for (int j = m - 2; j >= 0; j--) {
                ans.push_back(matrix[n - 1][j]);
            }
        }

        // Step 4: Left column (only if more than 1 column)
        if (m > 1) {
            for (int i = n - 2; i > 0; i--) {
                ans.push_back(matrix[i][0]);
            }
        }

        return ans;
    }
};
