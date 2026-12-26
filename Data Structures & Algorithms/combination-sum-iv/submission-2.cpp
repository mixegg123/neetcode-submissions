class Solution {
public:
    int ans;
    int combinationSum4(vector<int>& nums, int target) {
#if 1 //DP

        //因為同一個小問題一直重複出現,而大問題的答案可以由小問題直接加出來。兩個都成立,就用 DP。

        vector<int> dp(target+1, 0);
        dp[0] = 1;

        for(int i = 1;i<=target;i++)
        {
            for(auto n:nums)
            {
                if(i>=n)
                    dp[i] += dp[i-n];
            }
        }
        return dp[target];
#else
        ans = 0;

        dfs(nums, 0, target);

        return ans;
#endif
    }

    void dfs(vector<int> &n, int start, int target)
    {
        if(target == 0)
        {
            ans++;
            return;
        }

        for(int i = start;i<n.size();i++)
        {
            if(target-n[i] < 0) continue;

            dfs(n, 0, target-n[i]);
        }
    }
};