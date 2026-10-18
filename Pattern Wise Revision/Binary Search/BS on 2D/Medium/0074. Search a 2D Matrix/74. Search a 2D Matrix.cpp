// Brute Force Approach 

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int row = matrix.size();
        int col = matrix[0].size();
        
        for(int i=0;i<row;i++){
            for(int j=0;j<col;j++){
                if(matrix[i][j] == target)
                return 1;
            }
        }
        return 0;
    }
};


----------------------------------------------------------------------------------------------------------------

// Optimized Approach using Binary Search


class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();

        int start = 0, end = n * m - 1;

        while (start <= end) {
            int mid = start + (end - start) / 2;
            int row_index = mid / m;
            int col_index = mid % m;

            if (target == matrix[row_index][col_index])
                return true;
            else if (target > matrix[row_index][col_index])
                start = mid + 1;
            else
                end = mid - 1;
        }

        return false;
    }
};