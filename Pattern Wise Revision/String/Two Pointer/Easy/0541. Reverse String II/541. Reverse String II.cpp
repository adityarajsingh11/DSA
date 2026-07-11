class Solution {
public:
    string reverseStr(string s, int k) {

        for(int i=0;i<s.size();i+= 2*k){
            int left = i;

            // Agr last m k se kam character bachte hain
            int right = min(i+k-1, (int)s.size()-1);

            // First k character reverse karo
            while(left < right){
                swap(s[left],s[right]);
                left++;
                right--;
            }
        }

        return s;
    }
};