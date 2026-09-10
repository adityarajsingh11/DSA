class Solution {
public:
    vector<vector<int>> getPairs(vector<int>& numbers) {

        vector<vector<int>> res;

        sort(numbers.begin(), numbers.end());

        int start = 0;
        int end = numbers.size() - 1;

        while(start < end) {

            int sum = numbers[start] + numbers[end];

            if(sum == 0) {

                res.push_back({numbers[start], numbers[end]});

                // Skip duplicate left values
                while(start < end &&
                      numbers[start] == numbers[start + 1]) {
                    start++;
                }

                // Skip duplicate right values
                while(start < end &&
                      numbers[end] == numbers[end - 1]) {
                    end--;
                }

                start++;
                end--;
            }

            else if(sum < 0) {
                start++;
            }

            else {
                end--;
            }
        }

        return res;
    }
};