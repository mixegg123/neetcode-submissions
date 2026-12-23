class Solution {
public:
    int maxArea(vector<int>& heights) {
        
        int l = 0, r= heights.size()-1;
        int ans = 0;
        while(l<r)
        {
            int height = min(heights[l], heights[r]);
            ans = max(ans, height * (r-l));

            if(heights[l] < heights[r])
                l++;
            else
                r--;
        }

        return ans;
    }
};
