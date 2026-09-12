class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& nums) {

        map<int, vector<int>> diagonals;

        // Store elements according to i + j
        for(int i = 0; i < nums.size(); i++) {

            for(int j = 0; j < nums[i].size(); j++) {

                diagonals[i + j].push_back(nums[i][j]);
            }
        }

        vector<int> result;

        // Reverse each diagonal
        for(int d = 0; d < diagonals.size(); d++) {

            for(int j = diagonals[d].size() - 1; j >= 0; j--) {

                result.push_back(diagonals[d][j]);
            }
        }

        return result;
    }
};