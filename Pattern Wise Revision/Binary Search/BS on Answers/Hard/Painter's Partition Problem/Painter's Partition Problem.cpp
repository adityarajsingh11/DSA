class Solution {
public:
    bool ispossible(vector<int>& units, int n, int k, long long mid) {
        int painterCount = 1;
        long long boardsum = 0;

        for (int i = 0; i < n; i++) {

            if (units[i] > mid)
                return false;

            if (boardsum + units[i] <= mid) {
                boardsum += units[i];
            }
            else {
                painterCount++;

                if (painterCount > k)
                    return false;

                boardsum = units[i];
            }
        }

        return true;
    }

    int minTime(vector<int>& units, int k) {
        int n = units.size();

        if (k > n)
            return -1;

        long long s = 0, e = 0;

        for (int i = 0; i < n; i++) {
            s = max(s, (long long)units[i]);
            e += units[i];
        }

        long long ans = -1;

        while (s <= e) {
            long long mid = s + (e - s) / 2;

            if (ispossible(units, n, k, mid)) {
                ans = mid;
                e = mid - 1;
            }
            else {
                s = mid + 1;
            }
        }

        return (int)ans;
    }
};