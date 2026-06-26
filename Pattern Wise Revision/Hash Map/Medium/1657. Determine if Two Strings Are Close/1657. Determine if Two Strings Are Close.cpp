class Solution {
public:
    bool closeStrings(string word1, string word2) {

        // step1 : If dono ka size diff then not possible 
        if(word1.size() != word2.size())
        return false;

        // step2 : count the freqquency of each char in word1 and word2 
        unordered_map<char,int> freq1;
        unordered_map<char,int> freq2;

        for(int i=0;i<word1.size();i++){
            freq1[word1[i]]++;
        }

        for(int i=0;i<word2.size();i++){
            freq2[word2[i]]++;
        }

        // step3 : check if word1 ka char word2 m exist krta h 
        for(auto it : freq1){
            if(freq2.find(it.first) == freq2.end()){
                return false;
            }
        }

        // step4: store freq of each char of both word in vector 
        vector<int>f1;
        vector<int>f2;

        for(auto it : freq1){
           f1.push_back(it.second);
        }

        for(auto it : freq2){
           f2.push_back(it.second);
        }



        // step5 : sort the vector 
        sort(f1.begin(),f1.end());
        sort(f2.begin(),f2.end());

        // check if both vector are same 

        return f1 == f2;
        
        
    }
};