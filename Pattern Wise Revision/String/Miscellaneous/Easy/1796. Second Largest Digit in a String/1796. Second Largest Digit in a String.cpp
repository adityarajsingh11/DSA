// Method 1: Using vector and sorting

class Solution {
public:
    int secondHighest(string s) {
        
        vector<int> arr;

        for(int i = 0; i < s.size(); i++) {
            if(isdigit(s[i])) {
                arr.push_back(s[i] - '0');
            }
        }

        sort(arr.rbegin(), arr.rend());

        // duplicate remove
        for(int i = 1; i < arr.size(); i++) {
            if(arr[i] != arr[0]) {
                return arr[i];
            }
        }

        return -1;
    }
};

---

// Method 2: Using two variables to keep track of the largest and second largest digits

class Solution {
public:
    int secondHighest(string s) {
        
        int largest = -1;
        int second = -1;

        for(int i = 0; i < s.size(); i++) {
            
            if(isdigit(s[i])) {
                int digit = s[i] - '0';

                if(digit > largest) {
                    second = largest;
                    largest = digit;
                }
                else if(digit > second && digit != largest) {
                    second = digit;
                }
            }
        }

        return second;
    }
};
