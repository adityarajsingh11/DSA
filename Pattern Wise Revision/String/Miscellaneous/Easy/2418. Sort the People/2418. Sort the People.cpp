// Method 1 

class Solution {
public:
    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {


        // storing the heights according to heights 
        vector<pair<int,string>> v;

        for(int i = 0; i < names.size(); i++) {
            v.push_back({heights[i], names[i]});
        }

        sort(v.rbegin(), v.rend());

        vector<string> ans;

        for(int i = 0; i < v.size(); i++) {
            ans.push_back(v[i].second);
        }

        return ans;
    }
};


// Method 2 

class Solution {
public:
    vector<string> sortPeople(vector<string>& names, vector<int>& heights) {
        
        unordered_map<int, string> mp;

        for(int i = 0; i < names.size(); i++) {
            mp[heights[i]] = names[i];
        }

        sort(heights.rbegin(), heights.rend());

        vector<string> ans;

        for(int i = 0; i < heights.size(); i++) {
            ans.push_back(mp[heights[i]]);
        }

        return ans;
    }
};