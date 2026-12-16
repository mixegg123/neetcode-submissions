class Solution {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
#if 1
        //two-pointer
        int l = 0, r= arr.size()-1;

        //move l annd r to find the range k elements...
        while((r-l+1) > k)
        {
            if(abs(arr[l] - x) <= abs(arr[r]-x))
                r--;
            else
                l++;
        }

        vector<int> ans;
        for(int i = l;i<=r;i++)
            ans.push_back(arr[i]);

        return ans;
#else
        //miniHeap pair<int, int> diff and num
        vector<int> ans;
        using P = pair<int, int>;
        priority_queue<P, vector<P>, greater<P>> pq;
        for(auto i : arr)
        {
            pq.push({abs(x-i), i});
        }

        while(k--)
        {
            ans.push_back(pq.top().second);
            pq.pop();
        }
        sort(ans.begin(), ans.end());
        return ans;
#endif
    }
};