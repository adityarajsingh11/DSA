class Solution {
public:
    bool uniqueOccurrences(vector<int>& arr) {

       // hash map for storing frequency 
        unordered_map<int,int> freq;

        for(int i=0;i<arr.size();i++){
            freq[arr[i]]++;
        }

        // hash map for finding the uniqueness
        unordered_map<int,int> seen;

        for(auto it : freq){

            int frequency = it.second;

            if(seen[frequency] > 0){  // if already aa gya h mtlb seen m hoga tab
                return false;
            }
            seen[frequency] = 1;
        }

        return true;

        

        
    }
};