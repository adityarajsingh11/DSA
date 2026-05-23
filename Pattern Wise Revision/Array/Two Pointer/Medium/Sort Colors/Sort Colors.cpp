Input: nums = [2,0,2,1,1,0]
Output: [0,0,1,1,2,2]



// using the 2 pass 

class Solution {
public:
    void sortColors(vector<int>& nums) {

        int n = nums.size();

        // move 0 to front
        int left = 0;

        for(int i=0;i<n;i++){

            if(nums[i] == 0){

                swap(nums[i], nums[left]);

                left++;
            }
        }

        // move 2 to back
        int right = n-1;

        for(int i=n-1;i>=0;i--){

            if(nums[i] == 2){

                swap(nums[i], nums[right]);

                right--;
            }
        }
    }
};

-----------------------------------------------------------------------------------------------------------------
// By using the 1 pass
// Dutch National Flag Algorithm


class Solution {
public:
    void sortColors(vector<int>& nums) {

        int low = 0;
        int mid = 0;
        int high = nums.size()-1;

        while(mid <= high){

            // 0
            if(nums[mid] == 0){

                swap(nums[low], nums[mid]);

                low++;
                mid++;
            }

            // 1
            else if(nums[mid] == 1){

                mid++;
            }

            // 2
            else{

                swap(nums[mid], nums[high]);

                high--;
            }
        }
    }
};


Why NOT mid++ in last case ?

Because swapped element from right side is unknown.

Need to check it again.

Example

Suppose:
[2,0,1]

mid points to 2.

Swap:

[1,0,2]

Now new element at mid is:

1

Still needs processing. but if we do mid++ then we will skip 1 and it will be in wrong position.

So don't increment mid.