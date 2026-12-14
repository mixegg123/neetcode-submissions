class Solution {
public:

    int subarraySum(vector<int>& nums, int k) {
#if 1//hash map, prefix
        unordered_map<int, int> m; //prefix, cnt
        int sum = 0, ans = 0;
        m[0] = 1;//match target, count 1
/*
一段和為 k → 「現在的前綴和 − 某個舊的前綴和 = k」

移項: 舊的前綴和 = 現在的前綴和 − k

*/
        for(int num : nums)
        {
            //m[2] = 1, m[1] = 0, m[2] = 2, 2+2
            sum += num;
            ans += m[sum-k];
            m[sum]++;
        }
        return ans;
#else
        int ans = 0;
        for(int i = 0;i<nums.size();i++)
        {
            int tmp = nums[i];
            int l = i;
            while(l<nums.size())
            {
                if(tmp == k)
                    ans++;
                if(++l == nums.size())
                    break;
                tmp += nums[l];
            }
        }        
        return ans;
#endif
    }

};