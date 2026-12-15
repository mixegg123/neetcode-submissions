class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        //RRRGGG, first G

        int l = 0, r = nums.size()-1;
        int ans = -1;
        while(l<=r)
        {
            int m = l + (r-l) / 2;

            if(nums[m] == target)
                return m;

            if(nums[m] > target)
            {
                ans = m;
                r = m - 1;
            } else 
            {
                l = m + 1;
            }
        }

        return ans == -1 ? nums.size(): ans;
    }
};