class Solution {
public:
    bool canMake(vector<int>& bloomDay, int m, int k , int day){
        int flowers = 0;
        int bouquets = 0;

        for(int i=0;i<bloomDay.size();i++){
            // flower bloom ho gya 
            if(bloomDay[i] <= day){
                flowers++;

                // k adjacent flower mil gya 
                if(flowers == k){
                    bouquets++;
                    flowers = 0;  // yeh flower use ho gya
                }
            }
            else{
                // Adjacent break ho gya 
                flowers = 0;
            }
        }

        return bouquets >= m;
    }
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();

        // Agar total flower hi kam hai 
        if((long long)m*k > n){
            return -1;
        }

        // Binary Search on Answer (Days)
        int low = *min_element(bloomDay.begin(),bloomDay.end());
        int high = *max_element(bloomDay.begin(),bloomDay.end());

        int ans = -1;

        while(low <= high){
            int mid = low + (high-low)/2;

            //check kro ki mid day tak bouquets ban skte hain ya nhi
            if(canMake(bloomDay,m,k,mid)){
                ans = mid;
                high = mid-1;  // aur small day try kro
            }
            else{
                low = mid+1;  // aur wait krna padega 
            }
        }

        return ans;
        
    }
};