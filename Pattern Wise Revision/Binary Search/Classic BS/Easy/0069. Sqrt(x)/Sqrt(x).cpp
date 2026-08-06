Input: x = 4
Output: 2
Explanation: The square root of 4 is 2, so we return 2.


class Solution {
public:
long long int binarysearch(int n){ // long long isliye used kiya hu squrea m integer ki range se bahar chala jta
    int s = 0;
    int e = n;

    long long int ans = -1;

    while(s<=e){

        long long int  mid = s + (e-s)/2;

        long long int square = mid * mid;

        if(square == n){
            return mid;
        }
        else if(square < n){
            ans = mid;
            s = mid + 1;+
        }
        else{
            e = mid - 1;
        }
        
        
    }
    return ans;
}
    int mySqrt(int x) {
        return binarysearch(x);
    }
};