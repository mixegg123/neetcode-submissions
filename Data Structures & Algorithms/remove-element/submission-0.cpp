class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int l = 0;
        for(int r = 0;r<nums.size();r++)
        {
            //[2, 3, 2, 3]
            //[2, 2, 3, 3]
            if(nums[r] != val)
            {
                nums[l++] = nums[r];
            }
        }
        return l;
    }
};