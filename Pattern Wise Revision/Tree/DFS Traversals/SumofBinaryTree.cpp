/* A binary tree node has data, pointer to left child
   and a pointer to right child
struct Node
{
    int data;
    struct Node* left;
    struct Node* right;

    Node(int x){
        data = x;
        left = right = NULL;
    }
}; */

// Function to return a list containing the level order traversal in spiral form.
class Solution {
  public:
  // function to return the sum of node 
  void Total(Node*root,int &sum){
      if(root==NULL)
      return;
      
      sum = sum+root->data;
      Total(root->left,sum);
      Total(root->right,sum);
  }
    int sumBT(Node* root) {
        // code here
        int sum = 0;
        Total(root,sum);
        return sum ;
    }
};

// using the preorder traversal 



-------------------------------------------------------------------------------

/* A binary tree node has data, pointer to left child
   and a pointer to right child
struct Node
{
    int data;
    struct Node* left;
    struct Node* right;

    Node(int x){
        data = x;
        left = right = NULL;
    }
}; */

// Function to return a list containing the level order traversal in spiral form.
class Solution {
  public:
    int sumBT(Node* root) {
        // code here
        if(root== NULL)
        return 0;
        
        return(root->data+sumBT(root->left)+sumBT(root->right));
    }
};


// DFS + Recursion 
