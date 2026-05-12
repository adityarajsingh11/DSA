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
    int height(TreeNode *root,bool &valid){
        if(root == NULL)
        return 0;  // mtlb height 0 h 

        int L = height(root->left,valid);
        int R = height(root->right,valid);

        // balanced condition check 
        if(abs(L-R) > 1)
        valid = 0;  // mtlb balanced nhi h 

        return 1+max(L,R);  // return height 


    }


    bool isBalanced(TreeNode* root) {
        bool valid = 1; // initially assume it is balanced
        height(root,valid);
        return valid;
    }
};