// Method 1 (Prefix Sum) TC: O(n) SC: O(n)

class Solution {
public:
    int largestAltitude(vector<int>& gain) {

        int n = gain.size();

        vector<int>altitude(n+1);

        int sum = 0;
        altitude.push_back(0);



       // storing the altitude point 

        for(int i =0;i<n;i++){
            sum += gain[i];
            altitude.push_back(sum);
        }

        // finding the maximum among the vector 

        int maxi = altitude[0];

        for(int i=0;i<altitude.size();i++){
            maxi = max(maxi,altitude[i]);
        }

        return maxi;
    }
};



// Method 2 (Prefix Sum) TC: O(n) SC: O(1)

class Solution {
public:
    int largestAltitude(vector<int>& gain) {
        int sum = 0;
        int maxi = 0;

        for(int i = 0; i < gain.size(); i++)
        {
            sum += gain[i];
            maxi = max(maxi, sum);
        }

        return maxi;
    }
};