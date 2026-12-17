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
    vector<int> postorderTraversal(TreeNode* root) {
        //post order, L->R->ROOT
        vector<int> ans;
        dfs(root, ans);
        return ans;
    }

    void dfs(TreeNode *cur, vector<int> &ans)
    {
        if(!cur)
            return;
        dfs(cur->left, ans);
        dfs(cur->right, ans);
        ans.push_back(cur->val);
    }
};