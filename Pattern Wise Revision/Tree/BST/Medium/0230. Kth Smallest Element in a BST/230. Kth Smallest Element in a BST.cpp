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
    void minElement(TreeNode* root , int &ans,int &k){
        if(root == NULL){
            return;
        }
        minElement(root->left,ans,k);
        k--;

        if(k == 0){
            ans = root->val;
            return;
        }

        minElement(root->right,ans,k);
    }
    int kthSmallest(TreeNode* root, int k) {

        int ans = 0;
        minElement(root,ans,k);
        return ans;
    }
};