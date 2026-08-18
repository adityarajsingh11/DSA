/* Tree Node structure
class Node
{
    int data;
    struct Node *left;
    struct Node *right;

    Node(int x){
        data = x;
        left = NULL;
        right = NULL;
    }
};*/

class Solution {
  public:
  
   bool Dead(Node* root, int lower, int upper) {

       // No node
       if(!root)
           return 0;

       // Leaf node
       if(!root->left && !root->right) {

           // No possible value can be inserted
           if(root->data - lower == 1 &&
              upper - root->data == 1)
               return 1;

           else
               return 0;
       }

       // Check left and right subtree
       return Dead(root->left, lower, root->data) ||
              Dead(root->right, root->data, upper);
   }
   
    bool isDeadEnd(Node *root) {
        // Code here
        return Dead(root,0,INT_MAX);
        
    }
};