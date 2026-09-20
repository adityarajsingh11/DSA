class Solution {
  public:
  
    void rotateClockwise(string &s){
      char c = s[s.size()-1];  // store last character 
      int index = s.size()-2;
      
      while(index >= 0){
          s[index+1] = s[index];
          index--;
      }
      s[0] = c; // last char store at 0
    }
  
    void rotateantiClockwise(string &s){
      char c = s[0]; // store first character
      int index = 1;
      
      while(index < s.size()){
          s[index-1] = s[index];
          index++;
      }
      s[s.size()-1] = c; // first char store at last
    }
  
    bool isRotated(string& s1, string& s2) {
        // code here
        string clockwise = s1;
        string anticlockwise = s1;
        
        // clockwise check 
        rotateClockwise(clockwise); // rotate 2 times isliye 2 baar 
        rotateClockwise(clockwise);
        if(clockwise == s2)
        return 1;
        
        // anticlockwise check 
        rotateantiClockwise(anticlockwise); // rotate 2 times isliye 2 baar 
        rotateantiClockwise(anticlockwise);
        if(anticlockwise == s2)
        return 1;
        
        return 0;
        
        
    }
};

------------------------------------------------------------------

// Using Modulus Operator

class Solution {
  public:
    bool isRotated(string s1, string s2) {
        
        int n = s1.size();
        
        if (n != s2.size())
        return false;
        
        if (n < 2)
        return s1 == s2;

        // Left rotate by 2
        string left = "";
        for (int i = 0; i < n; i++) {
            left += s1[(i + 2) % n];
        }

        // Right rotate by 2
        string right = "";
        for (int i = 0; i < n; i++) {
            right += s1[(i - 2 + n) % n];  // +n to avoid negative
        }

        return (s2 == left || s2 == right);
    }
};

----------------------------------------------------------------------

// method 3: Using Substring
class Solution {
  public:
    bool isRotated(string s1, string s2) {
        
        if(s1.length() != s2.length())
        return false;
        
        if(s1.length() < 2)
        return s1 == s2;

        // left rotation by 2 anticlock
        string leftRot = s1.substr(2) + s1.substr(0, 2);

        // right rotation by 2 clockwise
        string rightRot = s1.substr(s1.length() - 2) + s1.substr(0, s1.length() - 2);

        return (s2 == leftRot || s2 == rightRot);
    }
};