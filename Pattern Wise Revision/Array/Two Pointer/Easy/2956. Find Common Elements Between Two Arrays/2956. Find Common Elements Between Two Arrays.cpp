class Solution {
public:
    vector<int> findIntersectionValues(vector<int>& nums1,vector<int>& nums2) {

        sort(nums1.begin(), nums1.end());
        sort(nums2.begin(), nums2.end());

        int i = 0;
        int j = 0;

        int ans1 = 0;
        int ans2 = 0;

        while (i < nums1.size() && j < nums2.size()) {

            if (nums1[i] < nums2[j]) {
                i++;
            }

            else if (nums1[i] > nums2[j]) {
                j++;
            }

            else {
                // Same value found
                int value = nums1[i];

                int count1 = 0;
                int count2 = 0;

                // Count frequency in nums1
                while (i < nums1.size() && nums1[i] == value) {
                    count1++;
                    i++;
                }

                // Count frequency in nums2
                while (j < nums2.size() && nums2[j] == value) {
                    count2++;
                    j++;
                }

                // This value contributes to both answers
                ans1 += count1;
                ans2 += count2;
            }
        }

        return {ans1, ans2};
    }
};