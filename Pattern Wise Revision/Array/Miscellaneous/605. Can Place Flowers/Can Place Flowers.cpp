class Solution {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {

        int size = flowerbed.size();
        int count = 0;

        for(int i = 0; i < size; i++) {

            if(flowerbed[i] == 1)
                continue;

            int prev;
            int next;

            if(i == 0)
            {
                prev = 0;
            }
            else
            {
                prev = flowerbed[i - 1];
            }

            if(i == size - 1)
            {
                next = 0;
            }
            else
            {
                next = flowerbed[i + 1];
            }

            if(prev == 0 && next == 0)
            {
                flowerbed[i] = 1;
                count++;
            }
        }

        if(count >= n)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
};