class Solution {
public:
    bool ispossible(vector<int>& books, int n, int students, long long mid) {
        int studentCount = 1;
        long long pagesum = 0;

        for (int i = 0; i < n; i++) {
            if (books[i] > mid)
                return false;

            if (pagesum + books[i] <= mid) {
                pagesum += books[i];
            }
            else {
                studentCount++;

                if (studentCount > students)
                    return false;

                pagesum = books[i];
            }
        }

        return true;
    }

    int findPages(vector<int>& books, int students) {
        int n = books.size();

        if (students > n)
            return -1;

        long long s = 0, e = 0;

        for (int i = 0; i < n; i++) {
            s = max(s, (long long)books[i]);
            e += books[i];
        }

        long long ans = -1;

        while (s <= e) {
            long long mid = s + (e - s) / 2;

            if (ispossible(books, n, students, mid)) {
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