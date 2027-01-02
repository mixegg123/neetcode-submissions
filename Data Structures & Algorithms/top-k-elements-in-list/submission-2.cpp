class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
       //bucket sort
       // 桶編號 = 出現次數 
       //bucket[次數].push_back(數字)
       //用「值」當 index,不互相比較,O(n)
       unordered_map<int, int> m; //<number, count>

        for(int num : nums)
            m[num]++;
        vector<vector<int>> bucket(nums.size()+1);//use count as idx

        for(auto [num, count] : m)
            bucket[count].push_back(num); //number w/ same count

        vector<int> ans;
        for(int i = nums.size(); i>=0; i--)
        {
            for(auto x : bucket[i])
            {
                ans.push_back(x);
                if(ans.size() == k) return ans;
            }
        }
        return ans;
    }
};
