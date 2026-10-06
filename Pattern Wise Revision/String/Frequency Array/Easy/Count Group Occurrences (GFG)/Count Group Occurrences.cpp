
class Solution {
  public:
    int getCount(string S, int N) {
        // code here.
        vector<int>freq(256,0);
        
        for(int i=0;i<S.size();i++){
            if(i==0 || S[i] != S[i-1])  // new group mila 
            freq[S[i]]++; // mtlb ascii value yani us index pr value increase ho rhi h 
        }
        
        int ans =0;
        for(int i=0;i<256;i++){
            if(freq[i] == N)
            ans++;
        }
        return ans;
    }
};