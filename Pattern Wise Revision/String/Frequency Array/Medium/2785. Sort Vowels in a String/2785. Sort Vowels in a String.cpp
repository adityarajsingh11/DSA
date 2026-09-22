class Solution {
public:
    string sortVowels(string s) {
        int n = s.size();
        
        vector<int>lower(26,0);
        vector<int>upper(26,0);

        for(int i =0;i<n;i++){

            if(s[i] =='a' || s[i] =='e' || s[i] =='i' || s[i] =='o' || s[i] =='u'){
                lower[s[i] - 'a']++;
                s[i] = '#';
            }
            else if(s[i] =='A' || s[i] =='E' || s[i] =='I' || s[i] =='O' || s[i] =='U'){
                upper[s[i] - 'A']++;
                s[i] = '#';
            }

        }

        string vowel;// store the vowel from s

        // uppercase phele becoz in increasing order 

        // for uppercase
        for(int i=0;i<26;i++){
            char ch = 'A'+i;  // convert into char i.e. 65+0 = 'A' 
            while(upper[i]){
                vowel += ch;
                upper[i]--;
            }
        }

        // for lowercase
        for(int i=0;i<26;i++){
            char ch = 'a'+i;  // convert into char i.e. 97+0 = 'a' 
            while(lower[i]){
                vowel += ch;
                lower[i]--;
            }
        }

        int first =0 , second =0; // second point kr vowel ko

        while(first < n && second < vowel.size()){
            if(s[first] == '#')
            {
                s[first] = vowel[second];
                
            }
            second++;
            first++;
           
        }
        return s;

    }
};