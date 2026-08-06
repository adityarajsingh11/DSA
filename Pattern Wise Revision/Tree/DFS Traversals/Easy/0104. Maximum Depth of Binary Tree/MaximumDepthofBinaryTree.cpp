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
    int maxDepth(TreeNode* root) {
        
        if(root == NULL)
        return 0; // Base case: Height of an empty tree is 0 
    

        // Height of the current node is 1 + maximum of left and right subtree heights
        return 1 + max(maxDepth(root->left),maxDepth(root->right));
        
    }
};

Note : height means number of nodes in the longest path from root to a leaf node. 


---------------------------------------------------------------------------------------------------------------


// User function template for C++

/*
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};
*/

class Solution {
  public:
    // Function to find the height of a binary tree.
   int height(Node* root){
    if(root == NULL)
        return -1; // Base case: Height of an empty tree is -1 becoz hm idar number of edges dekh rhe h 
    

    

    // Height of the current node is 1 + maximum of left and right subtree heights
    return 1 + max(height(root->left), height(root->right));
   }

}; 


Note : height means number of edges in the longest path from root to a leaf node.