class RandomizedSet {
public:

    vector<int> nums;
    unordered_map<int, int> mp;   // value -> index

    RandomizedSet() {

    }

    bool insert(int val) {

        // Already exists
        if(mp.find(val) != mp.end())
        {
            return false;
        }

        nums.push_back(val);
        mp[val] = nums.size() - 1;

        return true;
    }

    bool remove(int val) {

        // Value not present
        if(mp.find(val) == mp.end())
        {
            return false;
        }

        int index = mp[val];
        int lastElement = nums.back();

        // Put last element at the position of val
        nums[index] = lastElement;

        // Update index of last element
        mp[lastElement] = index;

        // Remove last element
        nums.pop_back();

        // Remove val from map
        mp.erase(val);

        return true;
    }

    int getRandom() {

        int randomIndex = rand() % nums.size();

        return nums[randomIndex];
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */