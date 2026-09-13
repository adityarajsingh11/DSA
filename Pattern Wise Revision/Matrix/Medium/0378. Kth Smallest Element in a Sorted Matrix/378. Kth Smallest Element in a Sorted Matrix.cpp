class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        int low = matrix[0][0];
        int high = matrix[n - 1][n - 1];

        while (low < high) {
            int mid = low + (high - low) / 2;
            int count = 0;

            // Count how many numbers <= mid
            for (int i = 0; i < n; i++) {
                count += upper_bound(matrix[i].begin(), matrix[i].end(), mid) - matrix[i].begin();
            }

            if (count < k) 
                low = mid + 1;
            else 
                high = mid;
        }
        return low;
    }
};


------------------------------------------------------------------------------------------------------------------

// manually counting the number of elements less than or equal to mid

class Solution {
public:

    int countLessEqual(vector<vector<int>>& matrix, int mid) {

        int count = 0;

        for(int i = 0; i < matrix.size(); i++) {

            int left = 0;
            int right = matrix[i].size();

            while(left < right) {

                int m = left + (right - left) / 2;

                if(matrix[i][m] <= mid)
                    left = m + 1;
                else
                    right = m;
            }

            count += left;
        }

        return count;
    }


    int kthSmallest(vector<vector<int>>& matrix, int k) {

        int n = matrix.size();

        int low = matrix[0][0];
        int high = matrix[n-1][n-1];

        while(low < high) {

            int mid = low + (high - low) / 2;

            int count = countLessEqual(matrix, mid);

            if(count < k)
                low = mid + 1;
            else
                high = mid;
        }

        return low;
    }
};