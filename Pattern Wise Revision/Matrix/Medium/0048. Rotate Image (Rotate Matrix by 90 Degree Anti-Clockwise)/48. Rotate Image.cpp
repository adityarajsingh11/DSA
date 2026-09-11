// Method 1 : Using extra space


class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {

        int n = matrix.size();

        vector<vector<int>>ans(n , vector<int>(n));

        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
              ans[j][n-1-i] = matrix[i][j];
            }
        }
       // copy back to original matrix
        matrix = ans;
        
    }
};

------------------------------------------------------------------------------------------------------------------------

// Without using extra space


class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();
        // In this method not using the extra space 

        // step 1 transpose (using the swap technique n*n upper triangular )
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                swap(matrix[i][j],matrix[j][i]);
            }
        }

        // step 2 reverse the matrix
        for(int i=0;i<n;i++){
            int start = 0,end = n-1;
            while(start < end){
                swap(matrix[i][start],matrix[i][end]);
                start++,end--;
            }
        }
        
        
    }
};