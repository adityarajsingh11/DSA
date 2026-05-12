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
    // Find index of target in the inorder array
    int findindex( vector<int>& in, int target, int start, int end) {
        for (int i = start; i <= end; i++) {
            if (in[i] == target) {
                return i;
            }
        }
        return -1;
    }

    // Recursive function to build the tree
    TreeNode* Tree(vector<int>& in,vector<int>& post, int Instart, int Inend, int& index) {
        // Base case
        if (Instart > Inend) {
            return NULL;
        }
    
        // Create the root node with the current postorder element
        TreeNode* root = new TreeNode(post[index]);
    
        // Find the position of the root in the inorder array
        int pos = findindex(in, post[index], Instart, Inend);
        index--; // Move to the previous postorder element
    
        // Build the right and left subtrees
        root->right = Tree(in, post, pos + 1, Inend, index);
        root->left = Tree(in, post, Instart, pos - 1, index);
    
        return root;
    }


    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        int index = postorder.size() - 1; // Initialize postorder index (starting from the last element)
        return Tree(inorder, postorder, 0, inorder.size() - 1, index);
    }
};