class Solution {
public:
   string binary(int num){
        string binary = "";

        while(num > 0){
            int rem = num%2;
            binary += to_string(rem);
            num = num/2;
        }
        reverse(binary.begin(),binary.end());
        return binary;
   }

    int calculateScore(int a, int b) {
        string s1 = binary(a);
        string s2 = binary(b);

        int countA = 0;
        for(int i=0;i<s1.size();i++){
            if(s1[i] == '1'){
                countA++;
            }
        }

        int countB = 0;
        for(int i=0;i<s2.size();i++){
            if(s2[i] == '1'){
                countB++;
            }
        }

        if(countA >= countB){
            return countA * countB;
        }
        else{
            return countB / countA;
        }
    }
};