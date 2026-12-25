class Solution {
public:
    int uniquePaths(int m, int n) {
        
        //dp[i][j] = dp[i-1][j] + dp[i][j-1];

        vector<int> dp(n+1, 0);
        dp[1] = 1;

        for(int i = 1; i<=m;i++)
        {
            for(int j = 1;j<=n;j++)
            {
                //printf("i:%d,j:%d,dp:%d\n",i,j,dp[j]);
                dp[j] = dp[j] + dp[j-1];
                //printf("i:%d,j:%d,dp[%d]:%d\n",i,j,j, dp[j]);
            }
        }

        return dp[n];
    }
};
