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
    //用-1判斷 在每次算高時 先看是否平衡, 已經不平衡 趕緊return -1
    bool isBalanced(TreeNode* root) {
        return height(root) != -1;
    }

    int height(TreeNode* cur)
    {
        if(!cur)
            return 0;

        int l = height(cur->left);
        if(l == -1)
            return -1;
        int r = height(cur->right);
        if(r == -1)
            return -1;

        if(abs(l-r)>1)
            return -1;
        
        return 1 + max(l,r);
    }
};
