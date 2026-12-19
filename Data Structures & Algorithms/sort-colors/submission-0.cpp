class Solution {
public:
    void sortColors(vector<int>& nums) {
        //three pointers... low, mid, high
        int low = 0, mid = 0, high = nums.size()-1;
/*
// LC 75 Sort Colors — Dutch National Flag,三指標,一遍 O(n)、O(1)
//
// [ 0 0 | 1 1 | ? ? ? | 2 2 ]
//   0區   1區   未看過   2區
//       low   mid   high
//   low  = 下一個 0 要放的位置
//   mid  = 正在看的格子
//   high = 下一個 2 要放的位置(最後一個未看過的格子)
//
// while (mid <= high)        ← [mid, high] 兩端都是未看過,剩 1 格也要看
//   看到 0 → swap(low, mid),low++,mid++
//            換過來的是 1(看過的)或自己 → mid 可以走
//   看到 1 → mid++
//            本來就在中間區尾巴,收進去就好
//   看到 2 → swap(mid, high),high--,mid 不動
//            換過來的來自未看過區 → 要再檢查一次
//
// 備案(兩遍):先數 0/1/2 個數,再依序寫回
*/

//叫 Dutch National Flag(荷蘭國旗問題)
        while(mid<=high)
        {
            if(nums[mid] == 0)
            {
                swap(nums[low], nums[mid]);
                low++;mid++;
            }
            else if(nums[mid] == 1)
            {
                mid++;
            }
            else if(nums[mid] == 2)
            {
                swap(nums[high], nums[mid]);
                high--;
            }

        }
    }
};