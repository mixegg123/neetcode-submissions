class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        //1. put index to tail of task, sort by enqueue time
        //2. sort by miniHeap with pair<orcessing time, int>
        //3. record current time, and number already be enqueue
        int n = tasks.size();
        using P = pair<int, int>;
        vector<int> ans;
        priority_queue<P, vector<P>, greater<P>> q;
        long long cur = 0, j = 0;
        for(int i = 0;i<tasks.size(); i++)
        {
            tasks[i].push_back(i);
        }
        //sort w/ enqueue time
        sort(tasks.begin(), tasks.end());
        cur = tasks[0][0];
    
        while(ans.size() < n)
        {
            //1. time fullfill, push
            while(j<n && tasks[j][0] <=cur)
            {
                //enqueue <processing time, idx>
                q.push({tasks[j][1], tasks[j][2]});
                j++;
            }

            //2. empty, update cur to last time
            if(q.empty())
            {
                cur = tasks[j][0];
                continue;
            }

            //pop for answer, and update cur
            auto [p, idx] = q.top();q.pop();
            ans.push_back(idx);
            cur += p;
        }

        return ans;
    }
};