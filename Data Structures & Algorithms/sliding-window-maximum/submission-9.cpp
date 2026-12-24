class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> ans;
        deque<int> q;

        int r = 0, l = 0, n = nums.size();

        while(r<n)
        {
            //decrasing order
            while(!q.empty() && nums[q.back()] < nums[r])
                q.pop_back();
            q.push_back(r);

            if(l>q.front())
                q.pop_front();

            if(r+1 >=k)
            {
                ans.push_back(nums[q.front()]);
                l++;
            }
            r++;
        }

        return ans;
    }
};
