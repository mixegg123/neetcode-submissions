class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
#if 1 //optimize
/*
// LC 918 Max Circular Subarray — O(n)
//
// 最大段只有兩種:
//   A 沒跨過結尾 → Kadane 找最大          [ . ███ . ]
//   B 跨過結尾   → 總和 − 中間最小的一段   [ █ . . ██ ]
//                (中間最小也用 Kadane,把 max 換成 min)
//
// 答案 = max(A, total − minSub)
// 陷阱:全部負數時 → total − minSub = 0(一個都沒選)
//       用 A < 0 判斷 → 直接回傳 A
*/
    int curmax = 0, curmin = 0;
    int bestmax = INT_MIN, bestmin=INT_MAX;
    int total = 0;
    for(int x : nums)
    {
        total += x;
        curmax = max(x, curmax+x);
        bestmax = max(bestmax, curmax);

        curmin = min(x, curmin+x);
        bestmin = min(bestmin, curmin);
    }

    //all negative - best min is zero, nothing taken and it's not allowed
    if((total - bestmin) == 0)
        return bestmax;

    return (total-bestmin > bestmax) ?total-bestmin:bestmax;

#else //brute force
        int ans = INT_MIN;
        for(int i = 0;i<nums.size();i++)
        {
            int j = i;
            int tmp = nums[j];
            j++;
            j %= nums.size();
            ans = max(ans, tmp);
            while(j != i)
            {
                tmp += nums[j];
                j++;
                j %= nums.size();

                ans = max(ans, tmp);
            }
        }
        return ans;
#endif
    }
};