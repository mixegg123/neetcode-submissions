class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        //Khan algo

        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses, 0);
        queue<int> q;
        vector<bitset<100>> pre(numCourses);
        //prev[v] --> v's dependecies
/*
pre[v] |= pre[u];    // u 的先修 → 也是 v 的先修
pre[v][u] = 1;       // u 本身 → 也是 v 的先修
// LC 1462 Course Schedule IV — Kahn + 往下傳先修集合
//
//     0          pre[v] = v 的所有先修(直接 + 間接)
//    / \         走 u→v 時:pre[v] |= pre[u]; pre[v][u] = 1;
//   1   2        入度 = 還有幾門先修沒傳資料過來
//    \ /         入度 0 → pre 完整 → 才能 pop、往下傳
//     3          結果:pre[3] = {0,1,2}(0 是從 1、2 繼承來的)
//
// 查詢 [u,v]:u 是不是 v 的先修 → pre[v][u](集合是 v 的)
// bitset<100>:大小要是常數;vector 要給 (n)
*/
        for(auto &p:prerequisites)
        {
            //adj[u]->v
            adj[p[0]].push_back(p[1]);

            //v's dependecies in u mask;
            //pre[v][u]
            pre[p[1]][p[0]] = 1;
            indegree[p[1]]++;
        }

        //start w/ indegree
        for(int i = 0;i<indegree.size();i++)
        {
            if(indegree[i] == 0)
                q.push(i);
        }

        while(!q.empty())
        {
            int u = q.front();q.pop();

            for(int &v : adj[u])
            {
                pre[v] |= pre[u];
                pre[v][u] = 1;
        
                indegree[v]--;
                if(indegree[v] == 0)
                    q.push(v);
            }
        }

        //final check
        vector<bool> ans;
        for(auto &q: queries)
        {
            ans.push_back(pre[q[1]][q[0]]);
        }
        return ans;
    }
};