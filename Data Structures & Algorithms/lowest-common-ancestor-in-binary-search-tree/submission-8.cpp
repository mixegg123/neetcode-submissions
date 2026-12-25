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
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
#if 0
        TreeNode *cur = root;
        while(cur)
        {
            if(cur->val > q->val && cur->val > p->val)
                cur = cur->left;
            else if(cur->val < q->val && cur->val < p->val)
                cur = cur->right;
            else
                return cur;
        }
        return nullptr;
#else
        if(!root || root == q || root == p)
            return root;
        TreeNode *l = lowestCommonAncestor(root->left, p, q);
        TreeNode *r = lowestCommonAncestor(root->right, p, q);

        if(l&&r)
            return root;

        return l ? l : r ;
#endif
    }
};
