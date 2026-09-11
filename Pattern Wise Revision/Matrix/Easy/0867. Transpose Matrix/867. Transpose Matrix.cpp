// for N x M matrix

class Solution {
public:
    vector<vector<int>> transpose(vector<vector<int>>& matrix) {
        int m = matrix.size();    // Number of rows
        int n = matrix[0].size(); // Number of columns
        
        // Create result matrix of size n x m
        vector<vector<int>> result(n, vector<int>(m));
        
        // Fill result matrix
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                result[j][i] = matrix[i][j];
            }
        }
        
        return result;
    }
};

------------------------------------------------------------------
// Without using extra space for N x N matrix only 

class Solution {
  public:
    vector<vector<int>> transpose(vector<vector<int>>& mat) {
        // code here
        int n = mat.size();
        
        for(int i=0;i<n;i++){
            for(int j =i+1;j<n;j++){
                swap(mat[i][j], mat[j][i]);
            }
        }
        return mat;
    }
};