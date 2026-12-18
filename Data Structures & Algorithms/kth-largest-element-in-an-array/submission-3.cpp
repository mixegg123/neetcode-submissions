class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> q;//default is maxHeap

        for(int r = 0;r<nums.size();r++)
        {
            q.push(nums[r]);
            if(q.size() > k)
            {

                q.pop();
            }
        }

        return q.top();
    }
};
