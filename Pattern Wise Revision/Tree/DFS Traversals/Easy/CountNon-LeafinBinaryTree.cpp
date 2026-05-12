/*Structure of the node of the tree is as
struct Node
{
    int data;
    struct Node* left;
    struct Node* right;
};
*/
// you are required to complete this function
// the function should return the count of Non-Leaf Nodes
class Solution {
  public:
    void total(Node* root,int &count){
        if(root == NULL)
        return;
        
        if(root->left || root->right)
        count++;
        
        total(root->left,count);
        total(root->right,count);
    }
    int countNonLeafNodes(Node* root) {
        // Code here
        int count = 0;
        total(root,count);
        return count;
        
    }
};


--------------------------------------------------------------
//User function Template for C++
/*Structure of the node of the tree is as
struct Node
{
    int data;
    struct Node* left;
    struct Node* right;
};
*/
// you are required to complete this function
// the function should return the count of Non-Leaf Nodes
class Solution {
  public:
    int countNonLeafNodes(Node* root) {
        // Code here
        if(!root)
        return 0;
        
        // leaf nodes
        if(!root->left && !root->right)
        return 0;
        
        return 1+countNonLeafNodes(root->left)+countNonLeafNodes(root->right);
    }
};