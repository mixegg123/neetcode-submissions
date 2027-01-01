class Solution {
public:
    int numSquares(int n) {
        vector<int> dp(n+1, n+1);
        dp[0] = 0;
        for(int i = 1; i<=n; i++)
        {
            for(int j=1;j<=i;j++)
            {
                if(i>=(j*j))
                {
                    dp[i] = min(dp[i], dp[i-j*j]+1);
                    //dp[1] =1;
                    //dp[2] = min(dp[2], dp[1] + 1); = 2
                    //dp[3] = min(dp[3], dp[2] + 1) = 3
                    //dp[4] = min(dp[4, do[3] + 1) = 4
                    //dp[4] = min(dp[4], dp[0] + 1)= 1
                }
            }
        }
        return dp[n];
    }
};