class Solution {
public:

    unordered_map<int, int> parent;

    // Finds the main parent (leader) of a value
    int find(int x) {

        // If x is not present, make it its own parent
        if (parent.find(x) == parent.end()) {
            parent[x] = x;
        }

        // Path Compression
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    int minOperations(vector<int>& nums) {

        parent.clear();

        int i = 0;
        int j = nums.size() - 1;

        int ans = 0;

        // Compare mirror elements using two pointers
        while (i < j) {

            // Find the leaders of both values
            int x = find(nums[i]);
            int y = find(nums[j]);

            // If both belong to different groups
            if (x != y) {

                // Merge both groups
                parent[x] = y;

                // Count one operation
                ans++;
            }

            i++;
            j--;
        }

        return ans;
    }
};