class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        //prefix sum
        unordered_map<int, int> m;
        m[0] = 1;// match taget,1
/*
nums = [5, 2, 1, 6],找和是 3 的連續一段。
② 長的減短的,剩下尾巴

[ 5 | 2 | 1 ]     8
[ 5 ]             5
    [ 2 | 1 ]     8 − 5 = 3 ✓ 找到了

prefix 就這一招:兩條都從頭開始,相減之後,前面一樣的部分抵銷掉。

③ 所以走到 8 的時候,腦中只問一句

我現在是 8,想剩 3
→ 前面要有一條是 5(8 − 3)
→ 有沒有出現過 5?有 → 找到一段    
*/
        int prefix = 0;
        int ans= 0;
        for(int num : nums)
        {
            prefix += num;
            ans += m[prefix-k];
            m[prefix]++;
        }

        return ans;
    }
};