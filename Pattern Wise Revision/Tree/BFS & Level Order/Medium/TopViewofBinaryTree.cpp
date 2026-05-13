/*
struct Node
{
    int data;
    Node* left;
    Node* right;
};
*/

class Solution {
  public:

    // leftmost aur rightmost horizontal distance find karo
    void find(Node* root, int pos, int &l, int &r){

        if(!root)
            return;

        l = min(pos, l);
        r = max(pos, r);

        // left = pos-1
        find(root->left, pos-1, l, r);

        // right = pos+1
        find(root->right, pos+1, l, r);
    }

    vector<int> topView(Node *root) {

        int l = 0;
        int r = 0;

        // range find karo
        find(root, 0, l, r);

        vector<int> ans(r-l+1);

        // check karega column fill hua ya nahi
        vector<int> filled(r-l+1, 0);

        queue<Node*> q;
        queue<int> index;

        q.push(root);

        // root ka index
        index.push(-1*l);

        while(!q.empty()){

            Node* temp = q.front();
            q.pop();

            int pos = index.front();
            index.pop();

            // first node hi top view me aayega
            if(!filled[pos]){
                filled[pos] = 1;
                ans[pos] = temp->data;
            }

            // left child
            if(temp->left){
                q.push(temp->left);
                index.push(pos-1);
            }

            // right child
            if(temp->right){
                q.push(temp->right);
                index.push(pos+1);
            }
        }

        return ans;
    }
};



-----------------------------------------------------------------------------------------------------------------

// Using the recursion concept

