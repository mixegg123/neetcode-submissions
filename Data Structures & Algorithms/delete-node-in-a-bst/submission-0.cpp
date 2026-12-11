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
    TreeNode* deleteNode(TreeNode* root, int key) {
        
        if(!root)
            return nullptr;
        
        if(root->val == key)
        {
            //no child
            if(!root->left && !root->right)
                return nullptr;

            //one child
            if(!root->left)
                return root->right;
            if(!root->right)
                return root->left;
            
            //two child
            TreeNode *cur = root->right;
            while(cur->left)
                cur = cur->left;
            //update to 繼任者
            root->val = cur->val;
            //reconstruct root
            root->right = deleteNode(root->right, cur->val);
            return root;
        }

        if(root->val > key)
            root->left = deleteNode(root->left, key);
        else
            root->right = deleteNode(root->right, key);
        
        return root;
    }
};