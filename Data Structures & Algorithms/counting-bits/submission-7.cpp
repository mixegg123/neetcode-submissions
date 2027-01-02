class Solution {
public:
    vector<int> countBits(int n) {
        vector<int> dp(n+1, 0);
/*
所以要算 i,只要問兩件事:

它是從誰接出來的?   → i >> 1   (把最後一位拿掉,就變回那個小數字)
最後接的是 0 還是 1? → i & 1    (看最後一位)

dp[6] = dp[6>>1] + i&1 = dp[3] + 0 
*/
        for(int i = 1;i<=n;i++)
        {
            dp[i] = dp[i>>1] + (i&1);
        }
        return dp;
    }
};
