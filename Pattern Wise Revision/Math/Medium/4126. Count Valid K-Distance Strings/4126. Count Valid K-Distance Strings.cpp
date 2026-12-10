class Solution {
public:
    long long mod = 1000000007;
    

    // using the binary exponentation to find the power
    long long power(long long a, long long b){
        long long ans = 1;

        while(b > 0){
            if(b % 2 == 1){
                ans = (ans * a) % mod;
            }

            a = (a * a) % mod;
            b = b / 2;

        }

        return ans;

    }
    int countValidStrings(int n, int k) {
        long long ans = power(26,min(n,k));

        if(n > k){
            ans = (ans * power(25,n-k)) % mod;


        }

        return ans;
        
    }
};