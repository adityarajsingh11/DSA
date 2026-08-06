Input: height = [1,8,6,2,5,4,8,3,7]
Output: 49
Explanation: The above vertical lines are represented by array [1,8,6,2,5,4,8,3,7]. In this case, the max area of water (blue section) the container can contain is 49.




class Solution {
public:
    int maxArea(vector<int>& height) {
        int n = height.size();
        int leftptr =0, rightptr = n-1;

        int maxwater = 0; // initially 

        while(leftptr < rightptr){
            int width = rightptr - leftptr;
            int Height = min(height[leftptr],height[rightptr]);

            int area = width * Height;
            maxwater = max(area,maxwater);

            if(height[leftptr] < height[rightptr])
            leftptr++;
            else
            rightptr--;

        }
        return maxwater;
    }
};