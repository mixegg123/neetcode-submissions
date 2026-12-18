class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        //merge sort
        for(int i = m;i<m+n;i++)
            nums1[i] = nums2[i-m];
        
        mergeSort(nums1, 0, m+n-1);
    }

    void mergeSort(vector<int> &n, int l, int r)
    {
        if(l>=r)
            return;
        int m = l + (r-l)/2;

        mergeSort(n, l, m);
        mergeSort(n, m+1, r);

        int i = l, j = m+1;

        vector<int> tmp;
        while(i<=m && j<=r)
        {
            tmp.push_back(n[i]<=n[j]?n[i++]:n[j++]);
        }

        while(i<=m) tmp.push_back(n[i++]);
        
        while(j<=r) tmp.push_back(n[j++]);

        for(int i = 0;i<tmp.size();i++)
            n[l+i] = tmp[i];
    }
};