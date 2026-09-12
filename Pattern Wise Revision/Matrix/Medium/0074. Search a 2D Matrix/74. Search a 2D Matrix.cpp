// Optimize solution 

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {

        int n = matrix.size();
        int m = matrix[0].size();

        for(int i = 0; i < n; i++) {

            // Check if target can be in this row
            if(matrix[i][0] <= target &&
               target <= matrix[i][m-1]) {

                int start = 0;
                int end = m - 1;

                while(start <= end) {

                    int mid = start + (end - start) / 2;

                    if(matrix[i][mid] == target)
                        return true;

                    else if(target > matrix[i][mid])
                        start = mid + 1;

                    else
                        end = mid - 1;
                }
            }
        }

        return false;
    }
};