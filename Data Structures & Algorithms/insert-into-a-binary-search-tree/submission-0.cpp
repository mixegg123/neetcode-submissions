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
    TreeNode* insertIntoBST(TreeNode* root, int val) {
#if 1
        //recursive
        if(!root)
        {
            return new TreeNode(val);
        }
        if(root->val > val) 
            root->left = insertIntoBST(root->left, val);
        else
            root->right = insertIntoBST(root->right, val);
        return root;
#else
        //while
        if(!root)
        {
            root = new TreeNode(val);
            return root;
        }

        TreeNode *cur = root;
        while(cur)
        {
            if(cur->val > val)
            {
                //left
                if(cur->left)
                {
                    cur = cur->left;
                } else
                {
                    cur->left = new TreeNode(val);
                    break;
                }
            } else
            {
                //right
                if(cur->right)
                    cur = cur->right;
                else {
                    cur->right = new TreeNode(val);
                    break;
                }
            }
        }
        return root;
#endif
    }
};