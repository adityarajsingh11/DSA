class Solution {
public:
    vector<vector<int>> rotateGrid(vector<vector<int>>& grid, int k) {
        
        int n = grid.size();       // number of rows
        int m = grid[0].size();    // number of cols
        int layers = min(n, m) / 2; // number of layers (rings)

        for (int layer = 0; layer < layers; layer++) {
            vector<int> vals;

            int top = layer, left = layer;
            int bottom = n - 1 - layer, right = m - 1 - layer;

            // Step 1: extract one layer (anti-clockwise order)
            for (int j = left; j <= right; j++) 
            vals.push_back(grid[top][j]);        // top row

            for (int i = top + 1; i <= bottom; i++) 
            vals.push_back(grid[i][right]);  // right col

            for (int j = right - 1; j >= left; j--) 
            vals.push_back(grid[bottom][j]); // bottom row

            for (int i = bottom - 1; i > top; i--) 
            vals.push_back(grid[i][left]);    // left col

            int len = vals.size();
            int rot = k % len; // effective rotations

            // Step 2: rotate array
            vector<int> rotated(len);
            for (int i = 0; i < len; i++) {
                rotated[i] = vals[(i + rot) % len]; //Rotation karte waqt vals se rotated fill karte hue anticlockwise shift karna hai

            }

            // Step 3: put back into grid
            int idx = 0;
            for (int j = left; j <= right; j++) 
            grid[top][j] = rotated[idx++];

            for (int i = top + 1; i <= bottom; i++) 
            grid[i][right] = rotated[idx++];

            for (int j = right - 1; j >= left; j--) 
            grid[bottom][j] = rotated[idx++];
            
            for (int i = bottom - 1; i > top; i--) 
            grid[i][left] = rotated[idx++];
        }

        return grid;
    }
};