// Brute Force Approach

class Solution {
public:
    int equalPairs(vector<vector<int>>& grid) {

        int n = grid.size();
        int count = 0;

        for(int row=0;row<n;row++){

            for(int col = 0;col <n;col++){

                bool same = true;
                
                for(int i=0;i<n;i++){
                    if(grid[row][i]  != grid[i][col])
                    same = false;
                }

                if(same){
                    count++;
                }
                
            }

        }

       return count;
        
    }
};



// Optimized Approach
// Using Hash Map

