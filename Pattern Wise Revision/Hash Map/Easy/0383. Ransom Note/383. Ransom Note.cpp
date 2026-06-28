// Method 1 

class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        
        for(int i=0;i<ransomNote.size();i++){
            bool found = false;

            for(int j=0;j<magazine.size();j++){
                

                if(magazine[j] == ransomNote[i]){
                    found = true;
                    magazine[j] = '#';
                    break;

                }
                
            }
            
            if(found == false){
               return false;
            }

            
        }

        return true;

        
    }
};



// Method 2 


class Solution {
public:
    bool canConstruct(string ransomNote, string magazine) {
        
        unordered_map<char , int> RansomNote;
        unordered_map<char , int> Magazine;


        for(int i=0;i<ransomNote.size();i++){
            RansomNote[ransomNote[i]]++;
        }

        for(int i=0;i<magazine.size();i++){
            Magazine[magazine[i]]++;
        }

        for(auto it : RansomNote){
            
            if(Magazine.find(it.first) == Magazine.end()){
                return false;
            }

            if(Magazine[it.first] < it.second)
            {
                return false;
            }
        }

        return true;
    }
};