/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int rob(TreeNode* root) {
        return max(dfs(root).first, dfs(root).second);
    }

    // {搶 self, 不搶}
    pair<int, int> dfs(TreeNode *cur)
    {
        if(!cur)
            return {0, 0};
 
        pair<int, int> pl = dfs(cur->left);
        pair<int, int> pr = dfs(cur->right);

        //robber self, so child must not robber return
        int first = cur->val + pl.second + pr.second;

        //選自己 → 小孩只能不選;不選自己 → 小孩各自挑比較大的
        //not robber self, pick max of robber child or not robber 
        int second = 
            max(pl.first, pl.second)+ 
            max(pr.first, pr.second);
        return {first, second};
    }
};