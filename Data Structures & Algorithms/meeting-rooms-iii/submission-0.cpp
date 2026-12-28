class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        //two miniHeap one for free room <idx>, one for <end time, idx>
        using P = pair<int, int>;
        priority_queue<int, vector<int>, greater<int>> free;
        priority_queue<P, vector<P>, greater<P>> busy;
        vector<int> count(n, 0);
        sort(meetings.begin(), meetings.end());

        for(int i = 0;i<n;i++)
            free.push(i);

        for(auto &e : meetings)
        {
            int start = e[0], dur = e[1] - e[0];

            while(!busy.empty() && busy.top().first <= start)
            {
                int room_num = busy.top().second; busy.pop();
                free.push(room_num);
            }

            //1. has free room; 2. force pop the first one
            int r;
            if(!free.empty())
            {
                r = free.top();free.pop();
                busy.push({start + dur, r});
            } else {
                auto [e, room_num] = busy.top(); busy.pop();
                r = room_num;
                busy.push({ e + dur ,r});
            }
            count[r]++;
        }

        int ans = 0;
        for(int i = 0;i<n;i++)
        {
            if(count[i] > count[ans])
                ans = i;
        }

        return ans;
    }
};