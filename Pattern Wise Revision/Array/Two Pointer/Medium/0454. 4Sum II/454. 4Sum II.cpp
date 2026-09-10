class Solution {
public:
    int fourSumCount(vector<int>& nums1,vector<int>& nums2,vector<int>& nums3,vector<int>& nums4) {

        int n = nums1.size();

        vector<int> sum1;
        vector<int> sum2;

        // A + B
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                sum1.push_back(nums1[i] + nums2[j]);
            }
        }

        // C + D
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                sum2.push_back(nums3[i] + nums4[j]);
            }
        }

        // Sort both pair-sum arrays
        sort(sum1.begin(), sum1.end());
        sort(sum2.begin(), sum2.end());

        int left = 0;
        int right = sum2.size() - 1;

        long long count = 0;

        while(left < sum1.size() && right >= 0) {

            long long sum =
                (long long)sum1[left] + sum2[right];

            if(sum < 0) {
                left++;
            }

            else if(sum > 0) {
                right--;
            }

            else {

                // Count same values in sum1
                long long leftCount = 1;

                while(left + 1 < sum1.size() &&
                      sum1[left] == sum1[left + 1]) {

                    leftCount++;
                    left++;
                }

                // Count same values in sum2
                long long rightCount = 1;

                while(right - 1 >= 0 &&
                      sum2[right] == sum2[right - 1]) {

                    rightCount++;
                    right--;
                }

                count += leftCount * rightCount;

                left++;
                right--;
            }
        }

        return count;
    }
};