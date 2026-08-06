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
    int findindex( vector<int>& in, int target, int start, int end) {
        for (int i = start; i <= end; i++) {
            if (in[i] == target) {
                return i;
            }
        }
        return -1;
    }

    // Recursive function to build the tree
    TreeNode* Tree( vector<int>& in, vector<int>& pre, int Instart, int Inend, int& index) {
        // Base case
        if (Instart > Inend) {
            return NULL;
        }

        // Create the root node with the current preorder element
        TreeNode* root = new TreeNode(pre[index]);

        // Find the position of the root in the inorder array
        int pos = findindex(in, pre[index], Instart, Inend);
        index++; // Move to the next preorder element

        // Build the left and right subtrees
        root->left = Tree(in, pre, Instart, pos - 1, index);
        root->right = Tree(in, pre, pos + 1, Inend, index);

        return root;
    }
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int index = 0; // Initialize preorder index
        return Tree(inorder, preorder, 0, inorder.size() - 1, index);
    }
};