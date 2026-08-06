Input: nums1 = [1,2,3], nums2 = [2,4,6]
Output: [[1,3],[4,6]]
Explanation:
For nums1, nums1[1] = 2 is present at index 0 of nums2, whereas nums1[0] = 1 and nums1[2] = 3 are not present in nums2. Therefore, answer[0] = [1,3].
For nums2, nums2[0] = 2 is present at index 1 of nums1, whereas nums2[1] = 4 and nums2[2] = 6 are not present in nums1. Therefore, answer[1] = [4,6].


class Solution {
public:
    vector<vector<int>> findDifference(vector<int>& nums1, vector<int>& nums2) {

        sort(nums1.begin(), nums1.end());
        sort(nums2.begin(), nums2.end());

        vector<int> a, b;

        int i = 0;
        int j = 0;

        while(i < nums1.size() && j < nums2.size()){

            // skip duplicates in nums1
            if(i > 0 && nums1[i] == nums1[i-1]){
                i++;
                continue;
            }

            // skip duplicates in nums2
            if(j > 0 && nums2[j] == nums2[j-1]){
                j++;
                continue;
            }

            if(nums1[i] == nums2[j]){
                i++;
                j++;
            }

            else if(nums1[i] < nums2[j]){
                a.push_back(nums1[i]);
                i++;
            }

            else{
                b.push_back(nums2[j]);
                j++;
            }
        }

        // remaining nums1
        while(i < nums1.size()){

            if(i == 0 || nums1[i] != nums1[i-1]){
                a.push_back(nums1[i]);
            }

            i++;
        }

        // remaining nums2
        while(j < nums2.size()){

            if(j == 0 || nums2[j] != nums2[j-1]){
                b.push_back(nums2[j]);
            }

            j++;
        }

        return {a,b};
    }
};



-------------------------------------------------------------------------------------------------------------

class Solution {
public:
    vector<vector<int>> findDifference(vector<int>& nums1,
                                       vector<int>& nums2) {

        unordered_map<int,int> mp1;
        unordered_map<int,int> mp2;

        for(int num : nums1)
        {
            mp1[num]++;
        }

        for(int num : nums2)
        {
            mp2[num]++;
        }

        vector<int> ans1;
        vector<int> ans2;

        for(auto it : mp1)
        {
            if(mp2.find(it.first) == mp2.end())
            {
                ans1.push_back(it.first);
            }
        }

        for(auto it : mp2)
        {
            if(mp1.find(it.first) == mp1.end())
            {
                ans2.push_back(it.first);
            }
        }

        return {ans1, ans2};
    }
};
