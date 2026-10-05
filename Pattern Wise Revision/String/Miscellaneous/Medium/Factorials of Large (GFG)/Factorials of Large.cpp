// C++ program to find factorial of large numbers : Overflow ho jata h 

class Solution {
public:
    vector<int> factorial(int n) {

        int fact = 1;

        // Calculate factorial
        for(int i = 1; i <= n; i++){
            fact *= i;
        }

        vector<int> ans;

        // Store digits
        while(fact > 0){
            ans.push_back(fact % 10);
            fact /= 10;
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};


--------------------------------------------------------------------------------------------------

// User function template for C++

class Solution {
  public:
    vector<int> factorial(int n) {
        // code here
        vector<int>ans(1,1);
        while(n>1){
            int carry =0;
            int result;
            int size = ans.size();
            
            for(int i=0;i<size;i++){
                result = ans[i]*n+carry;
                carry = result/10;
                ans[i] = result%10;
            }
            while(carry){
                ans.push_back(carry%10);
                carry = carry/10;
            }
            n--;
        }
        reverse(ans.begin(),ans.end());
        return ans;
        
    }
};