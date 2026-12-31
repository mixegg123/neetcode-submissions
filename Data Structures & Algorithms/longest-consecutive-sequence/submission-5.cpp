class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> s;
        for(auto num : nums)
            s.insert(num);
        
        int ans = 0;
        for(auto num : s)
        {
            if(s.find(num-1) == s.end())
            {
                int tmp = num;
                while(s.find(tmp) != s.end())
                {
                    ans = max(ans, tmp-num+1);
                    tmp++;
                }
            }
        }

        return ans;
    }
};
