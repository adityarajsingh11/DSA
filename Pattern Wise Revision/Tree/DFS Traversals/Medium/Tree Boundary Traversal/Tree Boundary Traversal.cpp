/*
// Tree Node
class Node {
  public:
    int data;
    Node* left;
    Node* right;

    // Constructor to initialize a new node
    Node(int val) {
        data = val;
        left = NULL;
        right = NULL;
    }
};
*/

class Solution {
  public:
  
  // Left Subtree
  void LeftSub(Node*root,vector<int> &ans){
      
      // base case leaf Node
      if(!root || (!root->left && !root->right))
      return;
      
      ans.push_back(root->data);  // phele daala
      
      if(root->left)
      LeftSub(root->left,ans);
      else
      LeftSub(root->right,ans);
      
  }
  
  // Leaf Node Ko insert 
  void leaf(Node*root,vector<int> &ans){
      
      // base case 
      if(!root)
      return;
      
      // leaf Node
      if(!root->left && !root->right){
          ans.push_back(root->data);
          return;
      }
      
      // left part
      leaf(root->left,ans);
       // right part
       leaf(root->right,ans);
  }
  
  // RightSub ko Reverse mai bhejna 
  void RightSub(Node*root,vector<int> &ans){
      
      if(!root || (!root->left && !root->right))
      return;
      
      // right part
      if(root->right)
      RightSub(root->right,ans);
      else
      RightSub(root->left,ans);
      
      ans.push_back(root->data);  // baad m after recursive call
      
    }
  
    vector<int> boundaryTraversal(Node *root) {
        // code here
        vector<int>ans;
        
        // root element 
        ans.push_back(root->data);
        
        // left boundary element except leaf 
        LeftSub(root->left,ans);
        
        // leaf ko insert kar do 
        if(root->left || root->right)
        {
            leaf(root,ans);
        }
        
        // right Boundary usko reverse order main daal do except  leaf Node
        RightSub(root->right,ans);
        
        return ans;
    }
};
