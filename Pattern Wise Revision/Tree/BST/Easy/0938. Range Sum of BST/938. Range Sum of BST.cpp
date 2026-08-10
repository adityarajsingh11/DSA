// Method 1 : Using extra space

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
    void inorder(TreeNode* root,vector<int>& nums){

        if(root == NULL)
        return;

        inorder(root->left,nums);
        nums.push_back(root->val);
        inorder(root->right,nums);
    }
    int rangeSumBST(TreeNode* root, int low, int high) {

        vector<int> nums;

        // step 1: find inorder
        inorder(root,nums);

        // step 2: find the values between low and high
        int sum = 0;

        for(int i=0;i<nums.size();i++){
            if(nums[i] >= low && nums[i] <= high){
                sum += nums[i];
            }
        }

        return sum;
        
    }
};

------------------------------------------------------------------------------------------------------

// Method 2 : Without using extra space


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
    int rangeSumBST(TreeNode* root, int low, int high) {

        if(root == NULL)
        return 0;

        // root is less than range 
        if(root->val < low){
            return rangeSumBST(root->right,low,high);
        }

        // Root is greater than range
        if(root->val > high){
            return rangeSumBST(root->left,low,high);
        }

        // root is inside range 
        return root->val + rangeSumBST(root->left,low,high) + rangeSumBST(root->right,low,high);
        
    }
};