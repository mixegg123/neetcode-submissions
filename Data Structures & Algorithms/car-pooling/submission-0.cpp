class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        //pair<+-number, position>
        using P = pair<int,int>;
        //vector<P> result;
        map<int, int> m; //map is acending order
        for(auto &v : trips)
        {
            //result.push_back({v[1], v[0]}); //<start, number passenger>
            //result.push_back({v[2], -1*v[0]});//<end, number passenger>
            m[v[1]] += v[0];
            m[v[2]] -= v[0];
        }

        int ans = 0;
        for(auto &tmp : m)
        {
            ans+=tmp.second;
            if(ans > capacity)
                return false;
        }

        return true;
    }
};