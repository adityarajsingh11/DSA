class Solution {
public:
    int myAtoi(string s) {
        
        if(s.size() == 0)
            return 0;

        // Remove leading white spaces using substr
        int i = 0;
        while(i < s.size() && s[i] == ' ') i++;
        s = s.substr(i); // remove leading spaces
        i = 0;           // reset i to start of new string

        // sign + or - 
        int sign = 1;
        if(i < s.size() && (s[i] == '-' || s[i] == '+')) { // sirf s[0] pr hi sign aayaega uske baad nhi
            if(s[i] == '-') 
            sign = -1;

            i++; // move past the sign
        }
        
        int ans = 0;
        while(i < s.size() && s[i] >= '0' && s[i] <= '9') {
            int num = s[i] - '0';

            // Overflow check
            if(ans > (INT_MAX - num) / 10) {
                if(sign == 1)
                    return INT_MAX;
                else
                    return INT_MIN;
            }

            ans = ans * 10 + num;
            i++;
        }

        return ans * sign;
    }
};
