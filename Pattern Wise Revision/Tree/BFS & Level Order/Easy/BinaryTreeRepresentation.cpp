class Solution {
  public:
    Node* buildTree(vector<int>& nodes) {
        if(nodes.size() == 0) return NULL;

        Node* root = new Node(nodes[0]);
        queue<Node*> q;
        q.push(root);

        int i = 1;

        while(!q.empty() && i < nodes.size()){
            Node* curr = q.front();
            q.pop();

            // Left child
            if(i < nodes.size()){
                curr->left = new Node(nodes[i]);
                q.push(curr->left);
                i++;
            }

            // Right child
            if(i < nodes.size()){
                curr->right = new Node(nodes[i]);
                q.push(curr->right);
                i++;
            }
        }

        return root;
    }
};

// This is BFS approach to build a binary tree from a level order traversal given in the form of a vector. 