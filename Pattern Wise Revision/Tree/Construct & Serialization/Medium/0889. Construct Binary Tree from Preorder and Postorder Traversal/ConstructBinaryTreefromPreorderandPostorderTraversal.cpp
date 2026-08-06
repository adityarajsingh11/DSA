/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 * };
 */

class Solution {
public:

    // find index in postorder
    int findindex(vector<int>& post, int target,int start, int end){

        for(int i = start; i <= end; i++){
            if(post[i] == target)
                return i;
        }

        return -1;
    }

    // recursive function
    TreeNode* Tree(vector<int>& pre,vector<int>& post,int start,int end,int& index){

        if(start > end)
            return NULL;

        // root create
        TreeNode* root = new TreeNode(pre[index]);

        index++;

        // leaf node
        if(start == end)
            return root;

        // next preorder element in Postorder wahi s pta chalta h subtree m kya hoga
        int pos = findindex(post,pre[index],start,end);

        // left subtree  call phele becoz preorder traversal s root le rhe h 
        root->left = Tree(pre, post,start, pos, index);

        // right subtree
        root->right = Tree(pre, post,pos+1, end-1, index);

        return root;
    }

    TreeNode* constructFromPrePost(vector<int>& preorder,vector<int>& postorder) {

        int index = 0;

        return Tree(preorder, postorder,0, postorder.size()-1,index);
    }
};


1. preorder se root lo
2. preorder[next] = left subtree root
3. usko postorder me find karo
4. left subtree size nikalo
5. recursively left/right build karo