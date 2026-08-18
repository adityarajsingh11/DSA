/* Structure of tree Node
class Node {
public:
    int data;
    Node *left;
    Node *right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};*/

class Solution {
public:

    void find(Node* root, vector<int>& ans, int low, int high) {

        // Base case
        if (root == NULL)
            return;

        // Current node is smaller than the range
        // So left subtree will also be smaller
        if (root->data < low) {
            find(root->right, ans, low, high);
        }

        // Current node is greater than the range
        // So right subtree will also be greater
        else if (root->data > high) {
            find(root->left, ans, low, high);
        }

        // Current node is inside the range
        else {
            // Inorder traversal
            find(root->left, ans, low, high);

            ans.push_back(root->data);

            find(root->right, ans, low, high);
        }
    }

    vector<int> nodesInRange(Node* root, int low, int high) {

        vector<int> ans;

        find(root, ans, low, high);

        return ans;
    }
};