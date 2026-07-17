class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        int n = digits.size();

        for(int i=n-1;i>=0;i--){

            // agr last digits 9 se kam hoga then increase 1 and just return digits
            //if nhi h then aage ke digits ko 1 increase then return digits
            if(digits[i] < 9){
                digits[i]++;
                return digits;
            }

            digits[i] = 0;
        }
        digits.insert(digits.begin(),1);
        return digits;

    }
};