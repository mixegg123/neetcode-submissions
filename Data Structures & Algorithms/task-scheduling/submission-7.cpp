class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        //maxheap, 多地先做
        queue<pair<int,int>> cool; //cnt, can executing time
        priority_queue<int> q; //cnt
        int cnt[26] = {0};
        for(char c : tasks)
            cnt[c-'A']++;
        
        for(int i = 0;i<26;i++)
        {
            if(cnt[i])
                cool.push({cnt[i],0});
        }

        int cycle = 0;
        while(!cool.empty() || !q.empty())
        {
            cycle++;
            while(!cool.empty() && cool.front().second <= cycle)
            {
                q.push(cool.front().first);
                cool.pop();
            }

            if(!q.empty())
            {
                int left = q.top()-1; q.pop();
                if(left != 0)
                    cool.push({left, cycle+n+1});
            }
        }
        return cycle;
    }
};
