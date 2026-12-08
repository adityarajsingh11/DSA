class Solution {
public:
    int candyDistribution(int numAdults, int numChildren) {
        int children = numChildren + 1;
        int time = 0;

        while (children > 0) {
            int extra = 0;

            if (numAdults < 4) {
                extra = 4 - numAdults;
            }

            children = children - 8 - extra;
            numAdults = max(0, numAdults - 4);

            if (children <= 0) {
                return time;
            }

            time += 5;
        }

        return time;
    }
};