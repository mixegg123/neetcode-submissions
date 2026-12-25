class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int l = 0;
        int ans = INT_MAX;
        int cur = 0;
        for(int r = 0;r<nums.size();r++)
        {
            cur += nums[r];
            while(cur >= target)
            {
                ans = min(ans, r-l+1);

                cur -= nums[l++];
            }
        }
        return ans == INT_MAX ? 0 : ans;
    }
};