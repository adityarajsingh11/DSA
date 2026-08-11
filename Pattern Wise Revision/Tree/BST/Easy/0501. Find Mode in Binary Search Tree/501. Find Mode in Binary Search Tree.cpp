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
    void inorder(TreeNode* root,vector<int>& arr){
        if(root == NULL)
        return;

        inorder(root->left,arr);
        arr.push_back(root->val);
        inorder(root->right,arr);
    }

    vector<int> findMode(TreeNode* root) {
        vector<int>arr;

        // Step 1 : inorder 
        inorder(root,arr);

        int count = 1;
        int maxCount = 0;

        vector<int> ans;


        // step 2 : count frequency 
        for(int i=1;i<=arr.size();i++){
            if(i < arr.size() && arr[i] == arr[i-1]){
                count++;
            }
            else{
                if(count > maxCount){
                    maxCount = count;

                    ans.clear();
                    ans.push_back(arr[i-1]);
                }
                else if(count == maxCount){
                    ans.push_back(arr[i-1]);
                }

                count = 1;
            }
        }

        return ans;
    }
};