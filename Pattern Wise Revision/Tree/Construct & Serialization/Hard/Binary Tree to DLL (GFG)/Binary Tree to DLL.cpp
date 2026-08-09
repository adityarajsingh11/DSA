/* Structure for tree and linked list
class Node {
  public:
    int data;
    Node *left, *right;

    Node(int x) {
        data = x;
        left = right = nullptr;
    }
};*/
class Solution {
  public:
  
   Node* prev = NULL;
   Node* head = NULL;

    void inorder(Node* root) {

        if(root == NULL)
            return;

        // Left
        inorder(root->left);

        // Current node
        if(prev == NULL) {
            head = root;
        }
        else {
            prev->right = root;
            root->left = prev;
        }

        // Current becomes previous
        prev = root;

        // Right
        inorder(root->right);
    }

    Node* treeToDLL(Node* root) {
        // code here
        
        inorder(root);

        return head;
        
    }
};

