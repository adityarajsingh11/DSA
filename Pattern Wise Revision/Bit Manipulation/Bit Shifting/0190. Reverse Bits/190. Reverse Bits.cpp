class Solution {
public:
    int reverseBits(int n) {

        int ans = 0;

        for(int i=0;i<32;i++){

            ans = ans << 1; // Shift ans left to make space
            
            // Put the last bit of n into ans
            int lastBit = n & 1;
            ans = ans + lastBit;
           
           // Remove the last bit from n
            n = n >> 1;


        }

        return ans;
        
    }
};