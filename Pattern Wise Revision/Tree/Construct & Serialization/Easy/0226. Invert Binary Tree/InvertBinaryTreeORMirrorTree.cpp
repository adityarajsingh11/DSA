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
    TreeNode* invertTree(TreeNode* root) {
        if(root == NULL)
        return NULL;
        
        TreeNode*temp = root->right;
        root->right = root->left;
        root->left = temp;
        
        // left part
        invertTree(root->left);
        // right part
        invertTree(root->right);

        return root;
    }
};


----------------------------------------------------------------

// If u want to check the both tree are Mirror Tree or not then use below code same as Identical Tree code 

/* Node structure
struct Node
{
    int data;
    Node* left, *right;
}; */

/* Given two trees, should return true if they are
   mirror of each other. */
class Solution {
  public:
    bool areMirror(Node* a, Node* b) {
        // Your code here
        
        // if both NULL mtlb mirror h 
        if(a==NULL && b== NULL){
            return 1;
        }
        
        // agr ek bhi NULL hua mtlb mirror nhi h 
        if(a==NULL || b==NULL){
            return 0;
        }
        
        // if left and right ka data match nhi hua then
        if(a->data != b->data){
            return 0;
        }
        
        return (areMirror(a->left,b->right) && areMirror(a->right,b->left));
        
    }
};

