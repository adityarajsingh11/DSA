class Solution {
public:
    void flatten(TreeNode* root) {

        while(root) {

            // Case 1: No left subtree
            if(!root->left) {
                root = root->right;
            }

            // Case 2: Left subtree exists
            else {

                // Find rightmost node of left subtree
                TreeNode* curr = root->left;

                while(curr->right)
                    curr = curr->right;

                // Attach original right subtree
                // after the rightmost node
                curr->right = root->right;

                // Move left subtree to the right
                root->right = root->left;

                // Remove left pointer
                root->left = NULL;

                // Move to next node
                root = root->right;
            }
        }
    }
};