// Method 1 : Inorder Traversal 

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

    TreeNode* first = NULL;
    TreeNode* second = NULL;
    TreeNode* prev = NULL;

    void inorder(TreeNode* root) {

        if (!root)
            return;

        // Left
        inorder(root->left);

        // Current
        if (prev != NULL && prev->val > root->val) {

            // First inversion
            if (first == NULL) {
                first = prev;
            }

            // Second inversion
            second = root;
        }

        prev = root;

        // Right
        inorder(root->right);
    }

    void recoverTree(TreeNode* root) {

        inorder(root);

        swap(first->val, second->val);
    }
};


--------------------------------------------------------------------------------------------------------
// Method 2 : Morris Traversal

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
    void recoverTree(TreeNode* root) {

        TreeNode*curr = NULL;
        TreeNode*first = NULL,*second = NULL;
        TreeNode*last = NULL,*persent = NULL;
        
        while(root){
            
            // left does not exist 
            if(!root->left){ 
                last = persent;
                persent = root;
                
                // Check if the current node violates the BST property
                if(last && last->val > persent->val){
                    if(!first)
                    first = last;
                    
                    second = persent;
                }
                root = root->right;
            }
            
            // left exist
            else{
                curr = root->left;
                
                 // Find the rightmost node in the left subtree
                while(curr->right && curr->right != root)
                curr = curr->right;
                
                if(!curr->right){  // left subtree not travesed yet 
                    curr->right = root;
                    root= root->left;
                }
                else{    // left subtree already traversed 
                    curr->right = NULL;
                    last = persent;
                    persent = root;
                    
                    // Check if the current node violates the BST property
                    if(last && last->val > persent->val){
                        
                        if(!first)
                        first = last;
                        
                        second = persent;
                    }
                    root = root->right;
                }
                    
            }
        }
        
        // Swap the values of the two nodes to fix the BST
        int num = first->val;
        first->val = second->val;
        second->val = num;
        
    }
};