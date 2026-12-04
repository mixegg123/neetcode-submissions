class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        //merge sort...

        mergeSort(nums, 0, nums.size() - 1);

        return nums;   
    }

    void mergeSort(vector<int> &a, int l, int r)
    {
        if(l>=r)
            return;
        
        int mid = l + (r-l)/2;

        mergeSort(a, l, mid);
        mergeSort(a, mid+1, r);

        int i = l, j = mid+1;

        vector<int> tmp;
        while(i<=mid && j<=r)
            tmp.push_back(a[i]>a[j] ? a[j++]:a[i++]);
        
        while(i<=mid) tmp.push_back(a[i++]);
        while(j<=r) tmp.push_back(a[j++]);

        for(int k = 0;k<tmp.size();k++)
            a[l+k] = tmp[k];
    }
};