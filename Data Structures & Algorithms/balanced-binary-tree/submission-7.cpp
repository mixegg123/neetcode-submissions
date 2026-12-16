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
    bool isBalanced(TreeNode* root) {
        
        if(!root)
            return true;

        int L = height(root->left);
        int R = height(root->right);

        return isBalanced(root->left) 
                && isBalanced(root->right) 
                && (abs(L-R)<=1);
    }

    int height(TreeNode* cur)
    {
        if(!cur)
            return 0;

        int l = height(cur->left);
        int r = height(cur->right);
        return 1 + max(l,r);
    }
};
