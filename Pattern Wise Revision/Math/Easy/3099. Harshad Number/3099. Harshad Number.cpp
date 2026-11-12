class Solution {
public:
    int sumOfTheDigitsOfHarshadNumber(int x) {

        string num = to_string(x);
        int sum = 0;


        for(int i=0;i<num.size();i++){

            sum += num[i] - '0';

        }

        if(x % sum == 0){
            return sum;
        }
        else{
            return -1;
        }
        
    }
};

----------------------------------------------------------------------------------------------

class Solution {
public:
    int sumOfTheDigitsOfHarshadNumber(int x) {

        int temp = x;
        int sum = 0;

        while (temp > 0) {

            int digit = temp % 10;

            sum += digit;

            temp = temp / 10;
        }

        if (x % sum == 0) {
            return sum;
        }

        return -1;
    }
};

