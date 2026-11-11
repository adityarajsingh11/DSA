// Method 1 - Brute Force Approach
class Solution {
public:
    bool checkPerfectNumber(int num) {

        int sum = 0;
        
        for(int i=1;i<num;i++){
            if(num % i == 0){
                sum += i;

            }
        }

        if(sum == num){
            return true;
        }
        else{
            return false;
        }
    }
};

-----------------------------------------------------------------------------------------------------------------


// Method 2 - Optimized Approach
class Solution {
public:
    bool checkPerfectNumber(int num) {

        if (num <= 1) 
        return false;

        int sum = 1;

        for (int i = 2; i <= num / i; i++) {

            if (num % i == 0) {

                sum += i;

                if (i != num / i) {
                    sum += num / i;
                }
            }
        }

        return sum == num;
    }
};