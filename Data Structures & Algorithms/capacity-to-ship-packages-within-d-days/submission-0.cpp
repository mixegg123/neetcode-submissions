class Solution {
public:
    int shipWithinDays(vector<int>& weights, int days) {
        //binary search
        // l = max weight
        // r = total weight.
        int l = 0, r = 0, ans = 0;
        for(auto w : weights)
        {
            l = max(l, w);
            r += w;
        }

        //RRRRGGGGG
        while(l<=r)
        {
            int m = l + (r-l)/2;

            if(canship(weights, m, days))
            {
                ans = m;
                r = m-1;
            } else
                l = m+1;
        }
        return ans;
    }

    bool canship(vector<int> &weights, int cap, int days)
    {
        //[3,3,3] cap is 5 不能用加總配除法 因為這樣答案會變2
        //所以要一個個算, 答案才是3
        int cur = 0, ans = 1;
        for(auto w : weights)
        {
            if(cur + w > cap)
            {
                cur = w;
                ans++;
            }
            else
                cur = cur + w;
        }

        return days >= ans;
    }
};