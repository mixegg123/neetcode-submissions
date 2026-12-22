class Solution {
public:

    struct Node {
        Node *next[26] = {};
        bool isEnd;
    };

    struct Node *root;
    int minExtraChar(string s, vector<string>& dictionary) {
        //dp[i] = 從 index i 到結尾這一段,最少會剩下幾個多餘的字元。
/*

建 Trie(把字典每個字插進去)
dp[n] = 0
for i = n-1 → 0:
    dp[i] = 1 + dp[i+1]          // 這個字元不要
    node = root
    for j = i → n-1:
        node = node 的 s[j] 小孩
        if node 不存在: break
        if node 是結尾: dp[i] = min(dp[i], dp[j+1])
return dp[0]

*/

//DP,Trie
        root = new Node();
        int n = s.size();
        vector<int> dp(n+1, 0);
        for(string &s : dictionary)
        {
            Node *cur = root;
            for(char &c: s)
            {
                if(!cur->next[c-'a'])
                    cur->next[c-'a'] = new Node();
                cur = cur->next[c-'a'];
            }
            cur->isEnd = true;
        }

        for(int i = n-1; i>=0; i--)
        {
            dp[i] = 1 + dp[i+1];
            Node *cur = root;
            for(int j = i ; j<n; j++)
            {
                cur = cur->next[s[j] - 'a'];
                if(!cur)
                    break;
                if(cur->isEnd)
                    dp[i] = min(dp[i], dp[j+1]);
            }
        }

        return dp[0];
    }
};