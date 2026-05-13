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
    vector<int> rightSideView(TreeNode* root) {
        // code here
        vector<int>ans;
        
        if(!root) // constraints
        return ans;
        
        queue<TreeNode*>q;
        q.push(root);
        
        while(!q.empty()){
            int n = q.size();
            ans.push_back(q.front()->val); // queue ke first element ko daalna h
            
            while(n--){
                TreeNode*temp = q.front();
                q.pop();
                
                // right side 
                if(temp->right)
                q.push(temp->right);
                
                // left side
                if(temp->left)
                q.push(temp->left);
            }
        }
        return ans;
    }
};






-----------------------------------------------------------------------------------------------------------------
// Using the recursion 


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

    void Rview(TreeNode*root,int level,vector<int>&ans){
        if(!root)
        return;
        
        if(level == ans.size())   // real concept 
        ans.push_back(root->val);
        
        Rview(root->right,level+1,ans);  // phele right then left 
        Rview(root->left,level+1,ans);
        
    }

    vector<int> rightSideView(TreeNode* root) {

        vector<int>ans;
       
       if(!root) // constraints
       return ans;
       
        Rview(root,0,ans);
       return ans;

    }
};