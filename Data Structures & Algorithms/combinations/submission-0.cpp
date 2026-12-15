class Solution {
public:
    vector<vector<int>> ans;
    vector<vector<int>> combine(int n, int k) {
        //[1,2,3] k = 2
        if(k>n)
            return ans;
        vector<int> tmp;
        dfs(n, 1, k, tmp);

        return ans;
    }

    void dfs(int n, int start, int k, vector<int> &tmp)
    {
        if(tmp.size() == k)
        {
            ans.push_back(tmp);
            return;
        }

        for(int i=start;i<=n;i++)
        {
            tmp.push_back(i);
            dfs(n, i+1, k, tmp);
            tmp.pop_back();
        }
    }

};