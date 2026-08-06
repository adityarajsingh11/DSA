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
    bool isCousins(TreeNode* root, int x, int y) {

        if(!root) 
        return false;

        if(x == y) 
        return false;

        queue<TreeNode*> q;
        q.push(root);

        while(!q.empty()){
            int n = q.size();
            bool foundX = false, foundY = false;

            for(int i = 0; i < n; i++){
                TreeNode* temp = q.front();
                q.pop();

                if(temp->val == x) 
                foundX = true;

                if(temp->val == y) 
                foundY = true;

                //  SAME PARENT CHECK KARO
                if(temp->left && temp->right){
                    if((temp->left->val == x && temp->right->val == y) ||
                    (temp->left->val == y && temp->right->val == x)){
                        return false;
                    }
                }

                if(temp->left) 
                q.push(temp->left);

                if(temp->right) 
                q.push(temp->right);
            }

            if(foundX && foundY) 
            return true;

            if(foundX || foundY) 
            return false;
        }

        return false;
    }
};


-----------------------------------------------------------------------------------------------------------------

/*Complete the function below
Node is as follows:
struct Node {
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
    bool parent(Node*root,int a,int b){
        if(!root)
        return 0;
        
        if(root->left && root->right){
            if(root->left->data == a && root->right->data == b)
            return 1;
            if(root->left->data == b && root->right->data == a)
            return 1;
            
            
            
        }
        return parent(root->left,a,b) || parent(root->right,a,b);
    }
    bool isCousins(Node* root, int a, int b) {

        if(root == NULL)
            return false;
    
        if(a == b)
            return false;
    
        queue<Node*> q;
        q.push(root);
    
        int l1 = -1 ,l2 = -1;
        int level = 0;
    
        while(!q.empty()){
    
            int n = q.size();
    
            while(n--){
    
                Node* temp = q.front();
                q.pop();
    
                if(temp->data == a)
                    l1 = level;
    
                if(temp->data == b)
                    l2 = level;
    
                if(temp->left)
                    q.push(temp->left);
    
                if(temp->right)
                    q.push(temp->right);
            }
            
            level++;
    
            // dono mil gaye
            if(l1 != -1 && l2 != -1){
    
                if(l1 != l2)
                    return false;
    
                break;
            }
    
            // sirf ek mila
            if((l1 != -1 && l2 == -1) ||
               (l1 == -1 && l2 != -1))
                return false;
    
            
        }
    
        // node nahi mila
        if(l1 == -1 || l2 == -1)
            return false;
    
        return !parent(root,a,b);
    }
};
