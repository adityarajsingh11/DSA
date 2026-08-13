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

        if(root == NULL)
        return NULL;
        
        // if target found in left side 
        if(root->val > key){
            root->left = deleteNode(root->left,key);
            return root;
        }
        // if target found in right side 
        else if(root->val < key){
            root->right = deleteNode(root->right,key);
            return root;
        }
        // if target == root
        else{
            // if target is leaf node 
            if(root->left == NULL && root->right == NULL){
                delete root;
                return NULL;
            }
            // if target node has one node 

            // if left node exist
            else if(root->right == NULL){
                TreeNode* temp = root->left;
                delete root;
                return temp;
            }
            // if right node exist 
            else if(root->left == NULL){
                TreeNode* temp = root->right;
                delete root;
                return temp;
            }

            //if 2 nodes exist left and right 
            else{
                //find the greatest element from left
                TreeNode* child = root->left;
                TreeNode* parent = root;

                // rightmost node tak pahuchna 
                while(child->right){
                    parent = child;
                    child = child->right;
                }

                if(root != parent){
                    parent->right = child->left;
                    child->left = root->left;
                    child->right = root->right;
                    delete root;
                    return child;
                }
                else{
                    child->right = root->right;
                    delete root;
                    return child;
                }
            }
        }
    }
};