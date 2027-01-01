class Solution {
public:
    int integerBreak(int n) {
        //dp[4]
        vector<int> dp(n+1, 0);
        dp[1] = 1;
        //O(n2)
//
// LC 343 Integer Break — 切割型 1D DP(Rod Cutting 原型)
//
// 題意:n 拆成 ≥2 個正整數,求最大乘積    10 = 3+3+4 → 36
//
// dp[i] = i 拆開後的最大乘積(一定要拆)
// 枚舉切一刀:i = j + (i-j)
//   每一塊都可以「拆或不拆」→ 各自取 max(本身, dp)
//   dp[i] = max(dp[i], max(j, dp[j]) * max(i-j, dp[i-j]))

        for(int i =2; i<=n;i++)
        {
            for(int j = 1; j<=i; j++)
            {
                // divide i-j, j
                dp[i] = 
                    max(dp[i],
                        max(i-j, dp[i-j]) * max(j, dp[j]));
            }
        }

        return dp[n];
    }
};