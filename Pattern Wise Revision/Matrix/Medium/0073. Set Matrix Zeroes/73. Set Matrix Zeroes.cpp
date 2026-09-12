// Using the extra Space of O(m+n)


class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        
        int n = matrix.size();
        int m = matrix[0].size();

        vector<int> row(n, 0);
        vector<int> col(m, 0);

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(matrix[i][j] == 0){
                     row[i] = 1;  // corresponding row ko 1 mark kiya
                     col[j] = 1;   // corresponding col ko 1 mark kiya
                }
                 
            }
        }
        
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(row[i] || col[j])  // agar kisi element ke corresponding row ya col mark h then make it 0
                matrix[i][j] = 0;
            }
        }

        
        
    }
};

------------------------------------------------------------------------------------------------------------------

// wihout using extra space of O(m+n) and using first row and first column as markers

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();

        // vector<int> row(n, 0);  -> matrix[..][0]
        // vector<int> col(m, 0);  -> matrix[0][..]
        
        int col0 =1;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(matrix[i][j] == 0){
                    // mark the i-th row
                    matrix[i][0] = 0;

                    // mark the j-th col
                    if(j != 0)
                    matrix[0][j] = 0;
                    else
                    col0 = 0;
                }
                 
            }
        }
        
        for(int i=1;i<n;i++){
            for(int j=1;j<m;j++){
                if(matrix[i][j] != 0){
                     // check the col and row
                     if(matrix[0][j] == 0 || matrix[i][0] ==0){
                        matrix[i][j] =0;
                     }
                }
                
            }
        }

        if(matrix[0][0] == 0){
            for(int j=0;j<m;j++)
            matrix[0][j] = 0;
        }

        if(col0 == 0){
            for(int i=0;i<n;i++){
                matrix[i][0] = 0;
            }
        }



        
        
    }
};
