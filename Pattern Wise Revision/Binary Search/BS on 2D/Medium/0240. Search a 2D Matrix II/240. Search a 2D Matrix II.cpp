// Using BS 
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();
        
        for(int i=0;i<n;i++){
            if(matrix[i][0] <= target && target <= matrix[i][m-1]){
                int start =0,end = m-1;

                while( start <= end){
                    int mid = start+(end-start)/2;

                    if(target == matrix[i][mid])
                    return 1;

                    else if(target > matrix[i][mid])
                    start = mid+1;

                    else 
                    end = mid-1;
                }
            }
        }
        return 0;
    }
};

-------------------------------------------------------

// Using Staircase Search

class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();

        int i = 0, j = m - 1; // start from top-right corner

        while (i < n && j >= 0) {

            if (matrix[i][j] == target)
            return true;

            else if (matrix[i][j] > target)
            j--; // move left
            
            else
                i++; // move down
        }

        return false;
    }
};

