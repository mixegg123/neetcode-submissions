class Solution {
public:
    int jump(vector<int>& nums) {
        int l = 0, r = 0, far = 0, step = 0;
        //[l..r] [l...r]
        // l is update by r+1, and r is update by far
        //因為一定走得完
        while(r<nums.size()-1)
        {
            for(int i = l;i<=r;i++)
                far = max(far, i+nums[i]);
            l = r + 1;
            r = far;
            step++;
        }
         return step;
    }
};
