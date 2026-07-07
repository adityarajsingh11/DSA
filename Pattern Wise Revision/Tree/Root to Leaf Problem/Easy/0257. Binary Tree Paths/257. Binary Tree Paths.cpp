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
    void dfs(TreeNode* root,string path,vector<string>& ans){
        if(root == NULL){
            return;
        }

        // Add current node to path
        path += to_string(root->val);

        // If leaf node, store the path
        if(root->left == NULL && root->right == NULL){
            ans.push_back(path);
            return;
        }

        // Add arrow before going to children 
        path += "->";

        dfs(root->left,path,ans);
        dfs(root->right,path,ans);
    }
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> ans;

        dfs(root,"",ans);

        return ans;
        
    }
};