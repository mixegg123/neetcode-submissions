class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        //monotonic stack
        using P = pair<int, int>; //temp, idx;
        stack<P> st;
        vector<int> ans(temperatures.size(), 0);
        for(int i = 0; i < temperatures.size(); i++)
        {
            while(!st.empty() && temperatures[i] > st.top().first)
            {
                ans[st.top().second] = (i-st.top().second);
                st.pop();
            }
            st.push({temperatures[i], i});
        }
        return ans;
    }
};
