class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        int maxProfit = 0;  // initially no profit

        int bestbuy = prices[0]; // 7

        for(int i=0;i<n;i++){
            if(prices[i] > bestbuy){
                maxProfit = max(maxProfit,prices[i] - bestbuy);
            }
            bestbuy = min(bestbuy,prices[i]);
           
        }


        return maxProfit;
    }
};
