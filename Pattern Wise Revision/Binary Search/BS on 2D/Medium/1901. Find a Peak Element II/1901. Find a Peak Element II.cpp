// Brute Force Approach

class Solution {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int current = mat[i][j];

                int top, bottom, left, right;

                // Top neighbor
                if (i > 0)
                    top = mat[i - 1][j];
                else
                    top = -1;

                // Bottom neighbor
                if (i < m - 1)
                    bottom = mat[i + 1][j];
                else
                    bottom = -1;

                // Left neighbor
                if (j > 0)
                    left = mat[i][j - 1];
                else
                    left = -1;

                // Right neighbor
                if (j < n - 1)
                    right = mat[i][j + 1];
                else
                    right = -1;


                if (current > top && current > bottom && current > left && current > right) {
                    return {i, j};  // Peak found
                }
            }
        }
        return {-1, -1};  // Not expected due to problem guarantee
    }
};

----------------------------------------------------------------------------------------------------------------

// Optimized Approach using Binary Search

class Solution {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {

        int rows = mat.size();
        int cols = mat[0].size();

        int left = 0, right = cols - 1;

        while(left <= right) {
            int midCol = (left + right) / 2;

            //step1: Find the row index of the maximum element in midCol
            int maxRow = 0;
            for (int r = 0; r < rows; r++) {
                if (mat[r][midCol] > mat[maxRow][midCol]) {
                    maxRow = r;
                }
            }

            int leftVal, rightVal, midVal;

            // Left neighbor
            if (midCol - 1 >= 0)
                leftVal = mat[maxRow][midCol - 1];
            else
                leftVal = -1;

            // Right neighbor
            if (midCol + 1 < cols)
                rightVal = mat[maxRow][midCol + 1];
            else
                rightVal = -1;

            // Middle value (always valid)
            midVal = mat[maxRow][midCol];


            // step2: Check peak condition
            if(midVal > leftVal && midVal > rightVal) {  // strictly greater than the left and the right 
                return {maxRow, midCol};
            }

            //step3: Move to the side with bigger neighbor
            else if(leftVal > midVal) {
                right = midCol - 1;
            } 
            else { // else → right neighbor bada hai (rightVal > midVal), toh right side mein jao.
                left = midCol + 1;
            }
        }
        return {-1, -1};  
    }
};