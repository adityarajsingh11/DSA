class Solution {
public:
    vector<int> lastVisitedCell(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        int row = 0;
        int col = 0;

        vector<vector<bool>> visited(m, vector<bool>(n, false));
        visited[0][0] = true;

        for (int i = 0; i < m * n; i++) {
            int newRow = row;
            int newCol = col;

            if (grid[row][col] == 'L') {
                newCol--;
            }
            else if (grid[row][col] == 'R') {
                newCol++;
            }
            else if (grid[row][col] == 'U') {
                newRow--;
            }
            else if (grid[row][col] == 'D') {
                newRow++;
            }

            // Check grid boundaries
            if (newRow < 0 || newRow >= m ||
                newCol < 0 || newCol >= n) {
                break;
            }

            // Check whether the cell is already visited
            if (visited[newRow][newCol]) {
                break;
            }

            row = newRow;
            col = newCol;

            visited[row][col] = true;
        }

        return {row, col};
    }
};