// Method 1 : Recursice Approach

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
};*/

class Solution {
  public:
  
    void inorder(Node* root, vector<int>& arr) {
        if (!root)
            return;

        inorder(root->left, arr);
        arr.push_back(root->data);
        inorder(root->right, arr);
    }
    
    vector<int> findCommon(Node* r1, Node* r2) {
        // code here
        vector<int> a, b;

        inorder(r1, a);
        inorder(r2, b);

        vector<int> ans;

        int i = 0;
        int j = 0;

        while (i < a.size() && j < b.size()) {

            if (a[i] < b[j]) {
                i++;
            }
            else if (a[i] > b[j]) {
                j++;
            }
            else {
                ans.push_back(a[i]);
                i++;
                j++;
            }
        }

        return ans;
        
    }
};


--------------------------------------------------------------------------------------------------------


// Method 2 : Iterative Approach



class Solution {
  public:
    // Function to find the nodes that are common in both BST.
    vector<int> findCommon(Node *r1, Node *r2) {
        // Your code here
        vector<int> ans;
        stack<Node*>s1;
        stack<Node*>s2;
        
        while(r1){
            s1.push(r1);
            r1 = r1->left;
            
        }
        
        while(r2){
            s2.push(r2);
            r2 = r2->left;
            
        }
        
        while(!s1.empty() && !s2.empty()){
            // top element equal hai then
            if(s1.top()->data == s2.top()->data){
                ans.push_back(s1.top()->data);
                r1 = s1.top()->right;
                s1.pop();
                r2 = s2.top()->right;
                s2.pop();
            }
            // if s1>s2
            else if(s1.top()->data > s2.top()->data){
                r2 = s2.top()->right;
                s2.pop();
            }
            else{
                r1 = s1.top()->right;
                s1.pop();
            }
            
            // again 
            while(r1){
            s1.push(r1);
            r1 = r1->left;
            
            }
            while(r2){
            s2.push(r2);
            r2 = r2->left;
            
             }
        }
        return ans;
        
    }
};

