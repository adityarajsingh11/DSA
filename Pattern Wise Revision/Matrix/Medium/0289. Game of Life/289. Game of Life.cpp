class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int n = board.size();
        int m = board[0].size();

        vector<int> dx = {0,0,1,1,1,-1,-1,-1};
        vector<int> dy = {1,-1,1,0,-1,1,0,-1};

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                
                int liveNeighbors = 0;

                for(int k=0;k<8;k++){
                    int x = i+dx[k];
                    int y = j+dy[k];

                    if (x >= 0 && x < n && y >= 0 && y < m &&
                        (board[x][y] == 1 || board[x][y] == -1)) {
                        liveNeighbors++;
                    }
                }


                // Rule 1 or Rule 3: live cell dies
                if (board[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3)) {
                    board[i][j] = -1; // mark as dead
                }

                // Rule 4: dead cell becomes live
                if (board[i][j] == 0 && liveNeighbors == 3) {
                    board[i][j] = 2; // mark as live
                }
            }
        }

        // Step 2: finalize board
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (board[i][j] == -1) 
                board[i][j] = 0;

                if (board[i][j] == 2) 
                board[i][j] = 1;
            }
        }


    }
};