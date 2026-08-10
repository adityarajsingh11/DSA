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
    void inorder(TreeNode* root,TreeNode*& curr){

        if(root == NULL){
            return;
        }
        
        // left
        inorder(root->left,curr);

        // Current
        root->left = NULL;
        curr->right = root;

        curr = root;

        // Right
        inorder(root->right,curr);


    }
    TreeNode* increasingBST(TreeNode* root) {
        TreeNode* dummy = new TreeNode(-1);

        TreeNode* curr = dummy;
        inorder(root,curr);

        return dummy->right;

    }
};