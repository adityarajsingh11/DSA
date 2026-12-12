// Brute Force Approach

class Solution {
public:
    int minRange(int a, int b, int c) {

        int x = a, y = b, z = c;

        // Case 1: No operation
        int range = max({a, b, c}) - min({a, b, c});

        // Taking integer a
        a = y + z;

        int maxA = max({a, y, z});
        int minA = min({a, y, z});

        int rangeA = maxA - minA;

        // Taking integer b
        b = x + z;

        int maxB = max({x, b, z});
        int minB = min({x, b, z});

        int rangeB = maxB - minB;

        // Taking integer c
        c = x + y;

        int maxC = max({x, y, c});
        int minC = min({x, y, c});

        int rangeC = maxC - minC;

        return min({range, rangeA, rangeB, rangeC});
    }
};

------------------------------------------------------------------------------------------------------------------------------------

// Optimized Approach


class Solution {
public:
    int minRange(int a, int b, int c) {

        //  Store all three numbers
        vector<int> nums = {a, b, c};

        //  Sort in ascending order
        sort(nums.begin(), nums.end());

        //  Get smallest, middle and largest
        int smallest = nums[0];
        int middle = nums[1];
        int largest = nums[2];

        //  Calculate range without operation
        int rangeWithoutOperation = largest - smallest;

        //  Return minimum possible range
        return min(rangeWithoutOperation, middle);
    }
};

