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
    bool isValidBST(TreeNode* root) {
        
        return dfs(root, INT_MIN, INT_MAX);
    }

    bool dfs(TreeNode *cur, int lw, int hi)
    {
        if(!cur)
            return true;
        
        return dfs(cur->left, lw, cur->val) && dfs(cur->right, cur->val, hi) && (cur->val > lw) && (cur->val < hi);
    }
};
