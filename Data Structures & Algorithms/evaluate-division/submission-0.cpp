class Solution {
public:
    unordered_map<string, vector<pair<string, double>>> adj;

    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        //a/b b/c
        vector<double> ans;

        for(int i = 0; i<equations.size();i++)
        {
            adj[equations[i][0]].push_back({equations[i][1], values[i]});
            adj[equations[i][1]].push_back({equations[i][0], 1/values[i]});
        }

        for(auto &q: queries)
        {
            if(adj.find(q[0]) == adj.end() || adj.find(q[1]) == adj.end())
            {
                ans.push_back(-1.0);
                continue;
            }
            unordered_set<string> seen;
            ans.push_back(dfs(q[0], q[1], 1.0, seen));
        }

        return ans;
    }

    double dfs(const string& cur, const string& target, double result,
           unordered_set<string>& seen) {

        if(cur == target)
            return result;
        
        seen.insert(cur);
        for(auto &[d, w] : adj[cur])
        {
            if(seen.count(d))
                continue;
            double res = dfs(d, target, result*w, seen);
            if(res != -1)
                return res;
        }
        return -1.0;
    }
};