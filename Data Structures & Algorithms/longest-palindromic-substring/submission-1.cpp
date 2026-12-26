class Solution {
public:
    string longestPalindrome(string s) {
        string ans;

        int min_start = 0;
        int max_len = 1;
        for(int i = 0;i<s.size();i++)
        {
            dfs(s, i, i, min_start, max_len);
            dfs(s, i, i+1, min_start, max_len);
        }
        return s.substr(min_start, max_len);
    }

    void dfs(string &s, int l, int r, int &start, int &len)
    {
        while(l>=0 && r<s.size() && s[l] == s[r])
        {
            if(r-l+1 > len)
            {
                len = r-l+1;
                start = l;
            }
            l--;
            r++;
        }
    }
};
