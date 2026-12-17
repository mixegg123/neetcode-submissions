class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        //prerequisites: p[1] -> p[0]

        vector<vector<int>> adj(numCourses);
        vector<int> indegree(numCourses, 0);
        queue<int> q;

        for(auto &p : prerequisites)
        {
            //u->v
            adj[p[1]].push_back(p[0]);
            indegree[p[0]]++;
        }

        for(int i = 0;i<numCourses;i++)
        {
            if(!indegree[i])
                q.push(i);
        }

        int nums = 0;
        while(!q.empty())
        {
            int u = q.front();q.pop();
            nums++;
            for(auto v : adj[u])
            {
                indegree[v]--;
                if(!indegree[v])
                    q.push(v);
            }
        }

        return nums == numCourses;
    }
};
