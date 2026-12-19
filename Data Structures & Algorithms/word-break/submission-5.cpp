class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        int n = s.size();
/*
dp[i] = 前 i 個字元,能不能完全由字典裡的字拼出來(true / false)
dp[0] = true:空字串什麼字都不用,就算「拼好了」。它是所有切法的起點
*/
        vector<bool> dp(n+1, false);
        dp[0] = true;

        for(int i = 1;i<=n;i++)
        {
            for(auto &w : wordDict)
            {
                int len = w.size();
                if(i>=len)
                {
                    bool match = (s.substr(i-len, len) == w);

                    dp[i] = match && dp[i-len];

                    if(dp[i])
                        break;
                }
            }
        }
        return dp[n];
        
    }
};
