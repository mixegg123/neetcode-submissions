class Solution {
public:
    bool search(vector<int>& nums, int target) {
        int l = 0, r = nums.size()-1;

/*
// LC 81 Search in Rotated Sorted Array II(有重複值)
//
// 旋轉陣列 = 兩段遞增接在一起,只有一個斷點(大 → 小)
//   4 5 6 7 | 1 2 3      前段每個數 > 後段每個數
//
// 先檢查 nums[m] == target → 找到就回傳
//
// 判斷哪一半有序(比較 nums[l] 和 nums[m]):
//   nums[l] < nums[m] → 斷點不在 [l..m] → 左半有序
//       target 在 [nums[l], nums[m]) → 往左 r=m-1,否則往右 l=m+1
//   nums[l] > nums[m] → 斷點在左半 → 右半有序(斷點只有一個)
//       target 在 (nums[m], nums[r]] → 往右 l=m+1,否則往左 r=m-1
//   nums[l] == nums[m] → 判斷不出來 → l++
//
// 為什麼相等時要 l++:
//   不能砍一半:[1,1,1,0,1] 和 [1,0,1,1,1] 的 l、m 都是 1,但斷點位置相反,
//               猜錯就會把 target 丟掉
//   l++ 是安全的:nums[m] 已經確定不是 target,而 nums[l] == nums[m],
//               所以 nums[l] 也不是 → 丟掉它不會損失任何東西
//
// 為什麼是 l++ 而不是 r--:
//   我們比較的是 nums[l] 和 nums[m],只知道「nums[l] 不是 target」
//   nums[r] 完全沒檢查過,它可能就是 target → r-- 可能把答案丟掉
//   例:[1,0,1,1,1] 找 1 沒問題,但 [1,1,1,2,1]... 重點是:
//       只能丟掉「確定不是答案」的那一端 → 跟 m 比較過的那一端 = l
//   (如果改成比較 nums[m] 和 nums[r],那相等時就變成 r--,道理一樣)
//
// 複雜度:平均 O(log n);最差 O(n)(例如 [1,1,1,1,0,1,1] 只能一格一格縮)
// 跟 LC 33 的差別只有「== 時 l++」這一行
*/


/*
情況 1:l 和 m 都在前段

4  5  6  7  1  2  3
l     m
nums[l]=4 < nums[m]=6  →  中間沒有斷點,左半有序 ✓

情況 2:斷點在 l 和 m 之間

6  7  1  2  3  4  5
l        m
nums[l]=6 > nums[m]=2  →  l 在大的那段,m 在小的那段

跨過斷點,就是從大的那段跳到小的那段,所以 nums[l] > nums[m]。
*/
        while(l<=r)
        {
            int m = l + (r-l)/2;

            if(nums[m] == target)
                return true;

            //前段的每個數,都比後段的每個數大
            //sort in left
            if(nums[l] == nums[m])
            {
                l++;
            }
            else if(nums[l]<nums[m])
            {
                if(nums[l]<=target && nums[m]>target)
                {
                    r = m - 1;
                } else
                {
                    l = m + 1;
                }
            } 
            //sort in right
            else
            {
                if(nums[m] < target && nums[r]>=target)
                {
                    l = m + 1;
                } else
                {
                    r = m - 1;
                }
            }

        }

        return false;
    }
};