// defining the node structure for build the tree
struct Node{
    int data;
    Node* left;
    Node* right;

    Node(int x){
        data = x;
        left = NULL;
        right = NULL;
    }
};

class Solution{
public:

    // inorder me target find karo
    int findindex(int inorder[],int target,int start,int end){

        for(int i = start; i <= end; i++){
            if(inorder[i] == target)
                return i;
        }

        return -1;
    }

    // tree build function
    Node* Tree(int inorder[],int preorder[],int Instart,int Inend,int &index,int N,bool &valid){

        // invalid case
        if(Instart > Inend)
        return NULL;

        // preorder out of bound
        if(index >= N){
            valid = false;
            return NULL;
        }

        // root create
        Node* root = new Node(preorder[index]);

        // inorder me root find karo
        int pos = findindex(inorder,preorder[index],Instart,Inend);

        // root inorder me nahi mila
        if(pos == -1){
            valid = false;
            return NULL;
        }

        index++;

        // left subtree
        root->left = Tree(inorder,preorder,Instart,pos-1,index,N,valid);

        // right subtree
        root->right = Tree(inorder,preorder,pos+1,Inend,index,N,valid);

        return root;
    }

    // generate postorder
    void post(Node* root,vector<int>& ans){

        if(!root)
        return;

        post(root->left, ans);
        post(root->right, ans);

        ans.push_back(root->data);
    }

    bool checktree(int preorder[],int inorder[],int postorder[],int N){

        int index = 0;

        bool valid = true;

        // tree build
        Node* root = Tree(inorder,preorder,0,N-1,index,N,valid);

        // invalid traversal
        if(!valid)
        return false;

        vector<int> ans;

        // generate postorder
        post(root, ans);

        // size mismatch
        if(ans.size() != N)
        return false;

        // compare
        for(int i = 0; i < N; i++){
            if(ans[i] != postorder[i])
                return false;
        }

        return true;
    }
};


method:

1. preorder + inorder se tree banao
2. us tree ka postorder nikalo
3. compare karo given postorder se

Agar same:

same tree

warna:

different tree