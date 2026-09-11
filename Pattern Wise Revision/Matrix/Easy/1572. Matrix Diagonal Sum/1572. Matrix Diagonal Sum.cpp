class Solution {
public:
    int diagonalSum(vector<vector<int>>& mat) {
        int n = mat.size();

        int primary =0;
        for(int i=0;i<n;i++){
            primary += mat[i][i];
        }

        int secondary =0;
        int i=0,j=n-1;
        while(j>=0){
            secondary += mat[i][j];
            i++,j--;
        }

        int totalSum = primary + secondary;

        // agar matrix ka size odd hai to center element dono baar count hua
        if (n % 2 == 1) {
            totalSum -= mat[n / 2][n / 2];
        }

        return totalSum;
        
    }
};