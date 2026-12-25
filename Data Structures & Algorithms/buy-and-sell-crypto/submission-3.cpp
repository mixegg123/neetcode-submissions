class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minp = INT_MAX;
        int best = 0;

        for(auto price:prices)
        {
            if(minp<price)
                best = max(best, price-minp);
            minp = min(minp, price);
        }
        return best;
    }
};
