class Solution {
  public:
   int ispossible(vector<int> &stall,int k,int mid){
       
        int cowcount = 1;
        int lastpos = stall[0];
        
        for(int i =0;i < stall.size();i++){
            
            if(stall[i]-lastpos >= mid){
                
                cowcount++;
                
                if(cowcount == k){
                    return true;
                }
                
                lastpos = stall[i];
            }
        }
        
        return false;
    }
    
    int aggressiveCows(vector<int> &stall, int k) {
        // code here
        
        sort(stall.begin(),stall.end());
        
        int s = 0;
        int maxi= -1;
        int mini = INT_MAX;
        
        for(int i = 0;i <stall.size(); i++){
            maxi = max(maxi ,stall[i]);
        }
        
        for(int i = 0;i <stall.size(); i++){
            mini = min(mini ,stall[i]);
        }
        
        
        int max = maxi - mini;
        
        int e = max;
        int ans = -1;
        
        
        while(s<=e){
            
            int mid =  s + (e-s)/2;
            
            if (ispossible(stall,k ,mid)){
                ans = mid;
                s = mid + 1;  // agr possible h tho distance increase kroo
            }
            
            else{
                e = mid -1;
            }
           
        }
        
        return ans;
        
    }
};