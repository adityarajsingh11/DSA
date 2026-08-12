/* Structure of a Binary Search Tree node
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
}; */

class Solution {
  public:
    Node* insert(Node* root, int key) {
        // code  here
        if (!root) {
            Node* temp = new Node(key);
            return temp;
        }
    
        // Traverse to the left subtree if the key is less than the current node's data
        if (key < root->data) {
            root->left = insert(root->left, key);
        } 
        // Traverse to the right subtree otherwise
        else {
            root->right = insert(root->right, key);
        }
    
        // Return the current node to maintain the structure of the tree
        return root;
    }
};