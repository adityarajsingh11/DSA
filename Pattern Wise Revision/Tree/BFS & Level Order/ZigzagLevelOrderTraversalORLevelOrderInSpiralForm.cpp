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
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {

        if(root == NULL) 
        return {};
         
        stack<TreeNode*>s1;  // from left to right
        stack<TreeNode*>s2;  // from right to left
        
        s1.push(root);  // Initially s1 ko fill kiya 
        

        vector<vector<int>>ans;
        
        while(!s1.empty()  || !s2.empty()){

            vector<int>res;
            
            if(!s1.empty()){  // s1 empty nhi h 
                while(!s1.empty()){
                    
                    TreeNode* temp = s1.top();
                    s1.pop();
                    res.push_back(temp->val);
                    
                    if(temp->left){
                        s2.push(temp->left); // phele right wla nikala h isliye left phele push kiya in s2
                    }
                    
                    if(temp->right){
                        s2.push(temp->right);
                    }
                }
                
            }
            
            else{  // ab s1 empty h 
                while(!s2.empty()){
                    TreeNode*temp = s2.top();
                    s2.pop();
                    res.push_back(temp->val);
                    
                    if(temp->right){
                    s1.push(temp->right); // phele left wla nikala h isliye right phele push kiya in s1
                    }
                
                    if(temp->left){
                        s1.push(temp->left);
                    }
                }
            }

            ans.push_back(res);
            
        }
        
        return ans;
        
        
    }
};

// solution at Leetcode har ek level ke liye ek vector banaya h aur usme us level ke nodes ke values store kiya h



-----------------------------------------------------------------------------------------------------------------

/*
Definition for Node
class Node {
    int data;
    Node *left;
    Node *right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};
*/
class Solution {
  public:
    vector<int> zigZagTraversal(Node* root) {
        // code here
        
        if(root == NULL) 
        return {};
         
        stack<Node*>s1;  // from left to right
        stack<Node*>s2;  // from right to left
        
        s1.push(root);  // Initially s1 ko fill kiya 
        vector<int>ans;
        
        while(!s1.empty()  || !s2.empty()){
            
            if(!s1.empty()){  // s1 empty nhi h 
                while(!s1.empty()){
                    
                    Node* temp = s1.top();
                    s1.pop();
                    ans.push_back(temp->data);
                    
                    if(temp->left){
                        s2.push(temp->left); // phele right wla nikala h isliye left phele push kiya in s2
                    }
                    
                    if(temp->right){
                        s2.push(temp->right);
                    }
                }
                
            }
            
            else{  // ab s1 empty h 
                while(!s2.empty()){
                    Node*temp = s2.top();
                    s2.pop();
                    ans.push_back(temp->data);
                    
                    if(temp->right){
                    s1.push(temp->right); // phele left wla nikala h isliye right phele push kiya in s1
                    }
                
                    if(temp->left){
                        s1.push(temp->left);
                    }
                }
            }
        }
        
        return ans;
        
    }
};

// solution at GFG me har ek level ke liye ek vector banane ki zarurat nhi h bas ek vector me sare nodes ke values store karne h zigzag order me