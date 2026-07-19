// Method 1: Brute Force

class Solution {
public:
    void duplicateZeros(vector<int>& arr) {

        int n = arr.size();

        for(int i=0;i<arr.size()-1;i++){

            if(arr[i] == 0){
                
                // Shift right
                for(int j=n-1;j>i;j--){
                    arr[j] = arr[j-1];
                }

                //Duplicate Zero
                arr[i+1] = 0;

                //skip duplicate zero
                i++;
            }
        }
    }
};

// Method 2: Two Pointer Approach

class Solution {
public:
    void duplicateZeros(vector<int>& arr) {

        int n = arr.size();
        int zeros = 0;

        for(int x : arr) {
            if(x == 0)
                zeros++;
        }

        int i = n - 1;
        int j = n + zeros - 1;

        while(i < j) {

            if(j < n){
                arr[j] = arr[i];
            }
            

            if(arr[i] == 0) {  // when we find zero then make it two copy 

                j--;

                if(j < n){
                    arr[j] = 0;
                }
                
            }

            i--;
            j--;
        }
    }
};