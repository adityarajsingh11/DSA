// Using extra space

class Solution {
  public:
    int findK(vector<vector<int>> &mat, int k) {
        // code here.
        
        int n = mat.size();
        int m = mat[0].size();
        
        vector<int> ans;

        int top = 0, bottom = n - 1;
        int left = 0, right = m - 1;

        while (top <= bottom && left <= right) {
            // Step 1 → Traverse Left to Right
            for (int j = left; j <= right; j++) {
                ans.push_back(mat[top][j]);
            }
            top++;

            // Step 2 → Traverse Top to Bottom
            for (int i = top; i <= bottom; i++) {
                ans.push_back(mat[i][right]);
            }
            right--;

            // Step 3 → Traverse Right to Left
            if (top <= bottom) {
                for (int j = right; j >= left; j--) {
                    ans.push_back(mat[bottom][j]);
                }
                bottom--;
            }

            // Step 4 → Traverse Bottom to Top
            if (left <= right) {
                for (int i = bottom; i >= top; i--) {
                    ans.push_back(mat[i][left]);
                }
                left++;
            }
        }

        // K-th element (1-based indexing)
        return ans[k - 1];
        
    }
};




-----------------------------------------------------------------------------------------------------------------

// Without using extra space

class Solution {
public:
    int findK(vector<vector<int>> &mat, int k) {

        int n = mat.size();
        int m = mat[0].size();

        int top = 0, bottom = n - 1;
        int left = 0, right = m - 1;

        int count = 0;

        while(top <= bottom && left <= right) {

            // Left → Right
            for(int j = left; j <= right; j++) {
                count++;

                if(count == k)
                    return mat[top][j];
            }
            top++;

            // Top → Bottom
            for(int i = top; i <= bottom; i++) {
                count++;

                if(count == k)
                    return mat[i][right];
            }
            right--;

            // Right → Left
            if(top <= bottom) {
                for(int j = right; j >= left; j--) {
                    count++;

                    if(count == k)
                        return mat[bottom][j];
                }
                bottom--;
            }

            // Bottom → Top
            if(left <= right) {
                for(int i = bottom; i >= top; i--) {
                    count++;

                    if(count == k)
                        return mat[i][left];
                }
                left++;
            }
        }

        return -1;
    }
};
