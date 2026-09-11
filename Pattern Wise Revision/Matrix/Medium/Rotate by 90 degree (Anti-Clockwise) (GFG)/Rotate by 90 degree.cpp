
// Without using extra space

class Solution {
  public:
    void rotateMatrix(vector<vector<int>>& matrix) {
        // code here
        int n = matrix.size();
        
        // in this tranpose of the matrix and after revrse the column
        // step 1 transpose (using the swap technique n*n upper triangular )
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                swap(matrix[i][j],matrix[j][i]);
            }
        }
        
        // step 2 reverse of the column
        for(int j=0;j<n;j++){
            int start = 0, end = n-1;
            while(start < end){
                swap(matrix[start][j] , matrix[end][j]);
                start++,end--;
            }
        }
    }
};
