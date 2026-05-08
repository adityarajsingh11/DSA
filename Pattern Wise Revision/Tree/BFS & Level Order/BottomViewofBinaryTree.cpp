// Function to return bottom view of binary tree

class Solution {
  public:
  
    // horizontal distance ka leftmost aur rightmost range find karo
    void find(Node* root, int pos, int &l, int &r) {
        if(!root)
        return;
        
        l = min(pos, l);
        r = max(pos, r);
    
        // left side -- pos - 1
        find(root->left, pos-1, l, r);
        
        // right side -- pos + 1
        find(root->right, pos+1, l, r);
    }
    
    vector<int> bottomView(Node *root) {
        
        int l = 0, r = 0;
        
        
        find(root, 0, l, r);
        
        vector<int> ans(r-l+1);
        
        
        queue<Node*> q;
        
        
        queue<int> index;  // storing the index of each node 
        
        q.push(root);
        
        // negative index avoid karne ke liye shift
        index.push(-l);
        
        while(!q.empty()) {
            
            Node* temp = q.front();
            q.pop();
            
            int pos = index.front();
            index.pop();
            
            // har baar overwrite karo
            // last node hi bottom view me rahega
            ans[pos] = temp->data;
            
            // left child
            if(temp->left) {
                q.push(temp->left);
                index.push(pos-1);
            }
            
            // right child
            if(temp->right) {
                q.push(temp->right);
                index.push(pos+1);
            }
        }
        
        return ans;
    }    
};


-----------------------------------------------------------------------------------------------------------------
// Using the recursion 


//Function to return a list containing the bottom view of the given tree.

class Solution {
  public:
    void find(Node*root,int pos,int &l ,int &r){
        if(!root)
        return;
        
        l = min(pos,l);
        r = max(pos,r);
    
        find(root->left,pos-1,l,r);
        find(root->right,pos+1,l,r);
    }
    
    
    void Bview(Node*root,int pos,vector<int>&ans,vector<int>&level,int l){
        if(!root)
        return;
        
        // If the current level is greater than the recorded level for this position
        if(level[pos]<l){  
            ans[pos] = root->data;
            level[pos] = l;
        }
        
        Bview(root->right,pos+1,ans,level,l+1);
        Bview(root->left,pos-1,ans,level,l+1);
        
    }
    
    vector<int> bottomView(Node *root) {
        // code here
         
        int l =0;
        int r =0;
        find(root,0,l,r);
        
        vector<int>ans(r-l+1);
        vector<int>level(r-l+1,INT_MIN);
        Bview(root,-l,ans,level,0);
        
        return ans;
    }    
};
