class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int prev = prices[0], profit = 0;
        for(int p : prices)
        {
            if(p>prev)
                profit += (p-prev);
            prev = p;
        }
        return profit;
    }
};