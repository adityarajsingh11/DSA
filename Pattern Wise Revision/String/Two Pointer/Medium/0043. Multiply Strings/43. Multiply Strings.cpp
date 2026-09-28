class Solution {
public:
    string multiply(string num1, string num2) {

        // Handle sign
        bool neg = false;
        if (num1[0] == '-') {
            neg = !neg;
            num1 = num1.substr(1);
        }
        if (num2[0] == '-') {
            neg = !neg;
            num2 = num2.substr(1);
        }
        
        
        // Remove leading zeros using for loop
        
        while (num1.size() > 1 && num1[0] == '0') 
        num1.erase(0, 1); 

        while (num2.size() > 1 && num2[0] == '0') 
        num2.erase(0, 1);
        
        

        if (num1 == "0" || num2 == "0") 
        return "0";

        int n = num1.size();
        int m = num2.size();
        vector<int> result(n + m, 0);

        // Multiply each digit (like pen-paper method)
        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                int mul = (num1[i] - '0') * (num2[j] - '0');
                int sum = mul + result[i + j + 1]; // add with carry

                result[i + j + 1] = sum % 10;      // current position
                result[i + j] += sum / 10;         // carry add
            }
        }

        // Convert result to string (skip leading zeros)
        string ans = "";
        bool leadingZero = true;

        for (int i = 0; i < result.size(); i++) {
            if (leadingZero && result[i] == 0) {
                continue;  // skip starting zeros
            } else {
                leadingZero = false;
                ans.push_back(result[i] + '0');
            }
        }

        // Agar ans empty hai to matlab number 0 tha
        if (ans.empty()) 
        ans =  "0";
        
        if(neg) 
        ans = "-" + ans;
        
         
        return ans;
        
    }
};