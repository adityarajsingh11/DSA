Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]
Output: 6

class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        vector<int> leftmax(n), rightmax(n);

        leftmax[0] = 0; // sabse left most wala 
        for(int i=1;i<n;i++)
        leftmax[i] = max(leftmax[i-1],height[i-1]);


        rightmax[n-1] = 0; // sabse last ka right tho hoga hi nhi isliye 
        for(int i = n-2;i>=0;i--)
        rightmax[i] = max(rightmax[i+1],height[i+1]);

        int water = 0 ; // initially zero store hoga 
        for(int i=0;i<n;i++){
            int miniheight = min(leftmax[i],rightmax[i]);
            int storedwater = miniheight - height[i];
            if(storedwater >=0)
            water = water + storedwater;
        }

        return water ;


    }
};

space complexity : O(n) 
time complexity : O(n)


------------------------------------------------------------------------------------------------------------------------------
Method 2 : Prefix and suffix array approach (optimized)

class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        if(n == 0) return 0;

        int maxheight = height[0], index = 0;

        // Find the index of the tallest building
        for(int i = 0; i < n; i++) {
            if(height[i] > maxheight) {
                maxheight = height[i];
                index = i;   // store index of tallest bar
            }
        }

        int water = 0, maxleft = 0, maxright = 0;

        // Left part (0 to index)
        for(int i = 0; i < index; i++) {
            if(maxleft > height[i]) {
                water += maxleft - height[i];
            } else {
                maxleft = height[i];
            }
        }

        // Right part (n-1 to index)
        for(int i = n - 1; i > index; i--) {
            if(maxright > height[i]) {
                water += maxright - height[i];
            } else {
                maxright = height[i];
            }
        }

        return water;
    }
};


space complexity : O(1)
time complexity : O(n)


------------------------------------------------------------------------------------------------------------------------------
Method 3 : Two pointer approach (optimized)


class Solution {
public:
    int trap(vector<int>& height) {

        int left = 0;
        int right = height.size()-1;

        int leftmax = 0;
        int rightmax = 0;

        int water = 0;

        while(left < right){

            if(height[left] < height[right]){

                if(height[left] >= leftmax)
                    leftmax = height[left];

                else
                    water += leftmax - height[left];

                left++;
            }

            else{

                if(height[right] >= rightmax)
                    rightmax = height[right];

                else
                    water += rightmax - height[right];

                right--;
            }
        }

        return water;
    }
};