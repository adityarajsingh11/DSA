class Solution {
public:
    string addstring(string num1 , string num2){
        int index1 = num1.size()-1;
        int index2 = num2.size()-1;

        int carry =0 ;
        int sum;
        string ans = "";


        // num1 ka size bada h num2 se 
        while(index2 >=0){
            sum = (num1[index1] - '0') + (num2[index2] - '0') + carry;
            carry = sum /10;
            char c = '0' + sum%10;
            ans += c;
            index1--,index2--;
        }

        // index1 bacha hua h becoz num1 bada h 
        while(index1 >=0){
            sum = num1[index1] -'0' + carry;
            carry = sum/10;
            char c = '0' + sum%10;
            ans += c;
            index1--;

        }

        if(carry){
            ans += '1';
        }    

            reverse(ans.begin(),ans.end());
            return ans;
        
    }

    string addStrings(string num1, string num2) {
        if(num1.size() > num2.size())
        return addstring(num1,num2);
        else
        return addstring(num2,num1);
    }
};

------------------------------------------------------------------------------------------------------------------

// Handing the Leading Zeros in the Strings in the string ans (GFG)

// User function template for C++
class Solution {
  public:
     string addstring(string num1 , string num2){
        int index1 = num1.size()-1;
        int index2 = num2.size()-1;

        int carry =0 ;
        int sum;
        string ans = "";

        while(index2 >=0){
            sum = (num1[index1] - '0') + (num2[index2] - '0') + carry;
            carry = sum /10;
            char c = '0' + sum%10;
            ans += c;
            index1--,index2--;
        }

        // index1 bacha hua h becoz num1 bada h 
        while(index1 >=0){
            sum = num1[index1] -'0' + carry;
            carry = sum/10;
            char c = '0' + sum%10;
            ans += c;
            index1--;

        }

        if(carry){
            ans += '1';
        }    

        reverse(ans.begin(),ans.end());
            
        // 🔹 Remove leading zeros  eg . 0000048  removes the leading zero
        int i = 0;
        while(i < ans.size()-1 && ans[i] == '0') {
            i++;
        }
        ans = ans.substr(i);


        return ans;
        
    }
    
    string findSum(string &num1, string &num2) {
        
        // Your code goes here
        if(num1.size() > num2.size())
        return addstring(num1,num2);
        else
        return addstring(num2,num1);
    }
};