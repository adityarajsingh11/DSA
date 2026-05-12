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
    vector<vector<int>> levelOrderBottom(TreeNode* root) {
         vector<vector<int>> ans;
        
        if(root == NULL) 
        return ans;

        queue<TreeNode*> q;
        q.push(root);

        while(!q.empty()){

            int size = q.size();
            vector<int> level;

            for(int i = 0; i < size; i++){
                TreeNode* curr = q.front();
                q.pop();

                level.push_back(curr->val);

                if(curr->left) 
                q.push(curr->left);

                if(curr->right) 
                q.push(curr->right);
            }

            ans.push_back(level);

             
        }

        reverse(ans.begin(), ans.end());  // for the reverse level order traversal

        return ans;
    }
};

// for the leetcode

-----------------------------------------------------------------------------------------------------------------

/*
struct Node
{
    int data;
    Node* left;
    Node* right;
}; */
class Solution {
  public:
    vector<int> reverseLevelOrder(Node *root) {
        // code here
        
        if(root ==NULL){
            return {};
        }
        
        queue<Node*>q;
        stack<int>st;
        
        q.push(root);
        
        while(!q.empty()){
            Node *temp = q.front();
            q.pop();
            
            st.push(temp->data);
            
            
            // phele right ko daalange then left ko 
            // becoz phele left wala niklega from stack se into vector 
            if(temp->right)
            q.push(temp->right);
            
            if(temp->left)
            q.push(temp->left);
        }
        
        vector<int>ans;
        
        while(!st.empty()){
            ans.push_back(st.top());
            st.pop();
        }
        
        return ans;
        
    }
};

