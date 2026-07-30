// Brute Force Approach
class Solution {
public:
    int thirdMax(vector<int>& nums) {

        sort(nums.begin(), nums.end(), greater<int>());

        int count = 1;

        for(int i = 1; i < nums.size(); i++) {

            if(nums[i] != nums[i-1]) {
                count++;

                if(count == 3)
                    return nums[i];
            }
        }

        return nums[0];
    }
};

// Optimized Approach

class Solution {
public:
    int thirdMax(vector<int>& nums) {

        long long first = LLONG_MIN;
        long long second = LLONG_MIN;
        long long third = LLONG_MIN;

        for(int num : nums){

            // Skip duplicates
            if(num == first || num == second || num == third)
            continue;

            if(num > first){

                third = second;
                second = first;
                first = num;
            }

            else if(num > second){

                third = second;
                second = num;
            }

            else if(num > third){

                third = num;
            }
        }

        // Means 3rd max nhi mila
        if(third == LLONG_MIN)
        return first;

        return third;
    }
};