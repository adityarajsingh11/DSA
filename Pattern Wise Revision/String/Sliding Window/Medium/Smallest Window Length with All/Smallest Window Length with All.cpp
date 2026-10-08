class Solution {
  public:
    int findSubString(string& s) {
        // code here
        vector<int>count(256,0);
        int first=0,second=0;
        int diff=0;
        int len = s.size();
        
        // phele unique char find kro and store into diff
        while(first<s.size()){
            
            if(count[s[first]] == 0){
                diff++;
            }
            
            count[s[first]]++;
            first++;
        }
        
        // reset the count
        for(int i=0;i<256;i++){
            count[i]=0;
        }
        
        
        first = 0;
        
        while(second<s.size()){
            // jabtak diff exist krta h jab tak window increase kro agar zero then all unique aa gya h 
            while(diff && second<s.size()){
                
                if(count[s[second]] == 0)
                diff--; // mtlb unique char mila
                
                count[s[second]]++;
                second++;
            }
            
            len = min(len,second-first);
            
            // diff ki value 1 na ban jaye mtlb decrease size
            while(diff != 1){
                len = min(len,second-first);
                count[s[first]]--;
                
                if(count[s[first]]==0)
                diff++;
                
                first++;
                
            }
        }
        
        return len;
        
    }
};