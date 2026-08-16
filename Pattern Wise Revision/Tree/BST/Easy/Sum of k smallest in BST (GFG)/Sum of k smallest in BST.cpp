

//User function Template for C++

/*
struct Node {
    int data;
    Node* right;
    Node* left;
    
    Node(int x){
        data = x;
        right = NULL;
        left = NULL;
    }
};
*/

// Function to find ceil of a given input in BST. If input is more 
// than the max key in BST, return -1 

void Ksum(Node*root,int&sum,int&K){

    if(!root)
    return;
    
    Ksum(root->left,sum,K);
    K--;
    
    if(K>=0)
    sum  += root->data;
    
    if(K<=0)
    return;

    
    Ksum(root->right,sum,K);
}
int sum(Node* root, int k) 
{ 
  
    // Your code here
    int sum =0;
    Ksum(root,sum,k);
    return sum;
    
    
} 