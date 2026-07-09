// Brute Force Approach

class Solution {
public:
    vector<vector<int>> matrixBlockSum(vector<vector<int>>& mat, int k) {

        int m = mat.size();
        int n = mat[0].size();

        vector<vector<int>> ans(m, vector<int>(n, 0));

        // Har cell ke liye block sum nikalo
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                int sum = 0;

                // Block ki row range
                int r1 = max(0, i - k);
                int r2 = min(m - 1, i + k);

                // Block ki col range
                int c1 = max(0, j - k);
                int c2 = min(n - 1, j + k);

                // Block ke saare elements add karo
                for (int r = r1; r <= r2; r++) {
                    for (int c = c1; c <= c2; c++) {
                        sum += mat[r][c];
                    }
                }

                ans[i][j] = sum;
            }
        }

        return ans;
    }
};

// Time Complexity: O(m * n * (2k + 1) * (2k + 1)) = O(m * n * k^2) , worst case time complexity is O(m * n * m * n) when k is large enough to cover the entire matrix 
// Space Complexity: O(m * n) for the answer matrix


// Optimized Approach using Prefix Sum

class Solution {
public:
    vector<vector<int>> matrixBlockSum(vector<vector<int>>& mat, int k) {
        int m = mat.size();
        int n = mat[0].size();

        // Prefix Sum Matrix
        vector<vector<int>> prefix(m+1,vector<int>(n+1,0));

        //Prefix Build kro
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){

                prefix[i][j] = 
                    mat[i-1][j-1] 
                    + prefix[i-1][j] 
                    + prefix[i][j-1] 
                    - prefix[i-1][j-1];
            }
        }

        vector<vector<int>> ans(m,vector<int>(n));

        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){

                int r1 = max(0,i-k);
                int c1 = max(0,j-k);


                int r2 = min(m-1,i+k);
                int c2 = min(n-1,j+k);

                ans[i][j] = 
                    prefix[r2+1][c2+1] 
                    - prefix[r1][c2 + 1]  
                    - prefix[r2 + 1][c1] 
                    + prefix[r1][c1];
            }
        }
        return ans;
    }
};

// Time Complexity: O(m * n) for building prefix sum + O(m * n) for calculating block sum = O(m * n)