class Solution {
public:
    string binary(int num) {
        string s = "";

        while (num > 0) {
            int rem = num % 2;
            s += to_string(rem);
            num /= 2;
        }

        reverse(s.begin(), s.end());
        return s;
    }

    int decimal(string s) {
        int ans = 0;

        for (int i = 0; i < s.size(); i++) {
            ans = ans * 2 + (s[i] - '0');
        }

        return ans;
    }

    int findComplement(int num) {
        // Step 1: Decimal to binary
        string s1 = binary(num);

        // Step 2: Flip bits
        for (int i = 0; i < s1.size(); i++) {
            if (s1[i] == '0') {
                s1[i] = '1';
            } else {
                s1[i] = '0';
            }
        }

        // Step 3: Binary to decimal
        return decimal(s1);
    }
};