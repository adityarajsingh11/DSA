class Solution {
  public:
    bool sumOfRowCol(vector<vector<int>> &mat) {
        // code here
        
        int N = mat.size();
        int M = mat[0].size();
        
        int limit = min(N, M); // jitne row aur column dono exist karte hain
        
        for(int i = 0; i < limit; i++) {
            int rowSum = 0, colSum = 0;
            
            // row i ka sum
            for(int j = 0; j < M; j++) {
                rowSum += mat[i][j];
            }
            
            // column i ka sum
            for(int j = 0; j < N; j++) {
                colSum += mat[j][i]; // yaha pr row pr iterate ho rha h 
            }
            
            if(rowSum != colSum) 
            return 0; // agar mismatch ho gaya
        }
        return 1; // sab equal mile
        
        
    }
};