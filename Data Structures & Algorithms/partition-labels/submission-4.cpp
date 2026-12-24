class Solution {
public:
    vector<int> partitionLabels(string s) {
        int cnt[26] = {0};

        //store the last index of each word
        for(int i = 0; i<s.size(); i++)
            cnt[s[i]-'a']=i;
        
        int l = 0, end = 0;
        vector<int> ans;
        for(int r = 0;r<s.size();r++)
        {
            end = max(end, cnt[s[r] - 'a']);
            
            if(r == end)
            {
                ans.push_back(r-l+1);
                l = end+1;
            }
        }

        return ans;
    }
};
