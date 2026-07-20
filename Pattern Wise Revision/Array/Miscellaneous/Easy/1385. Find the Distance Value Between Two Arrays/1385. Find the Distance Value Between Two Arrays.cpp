// Method 1: Brute Force 

class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        
        int count = 0;

        for(int i=0;i<arr1.size();i++){
            bool found = false;

            for(int j=0;j<arr2.size();j++){

                if(abs(arr1[i] - arr2[j]) <= d){
                    found = true;
                    break;
                }

            }

            if(found == false){
                count++;
            }
        }

        return count;


    }
};

// Method 2: Using Binary Search

class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        
        sort(arr2.begin(),arr2.end());

        int ans = 0;

        for(int x: arr1){

            int low = 0;
            int high = arr2.size() - 1;

            while(low <= high){
                int mid = low + (high-low) / 2;

                if(arr2[mid] < x-d){
                    low = mid+1;
                }
                else{
                    high = mid -1;
                }
            }

            if(low == arr2.size() || arr2[low] > x + d){
                ans++;
            }
        }

        return ans;
    }
};