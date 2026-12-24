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
                if(i>=w.size())
                {
                    if(s.substr(i-w.size(), w.size()) == w)
                        dp[i] = dp[i] || dp[i-w.size()];
                }
            }
        }
        return dp[n];
        
    }
};
