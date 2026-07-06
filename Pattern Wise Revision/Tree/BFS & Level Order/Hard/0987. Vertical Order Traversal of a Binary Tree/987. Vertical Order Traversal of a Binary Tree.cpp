class Solution {
public:

    void find(TreeNode* root, int col, int &l, int &r)
    {
        if(root == NULL)
            return;

        l = min(l, col);
        r = max(r, col);

        find(root->left, col - 1, l, r);
        find(root->right, col + 1, l, r);
    }

    vector<vector<int>> verticalTraversal(TreeNode* root)
    {
        int l = 0, r = 0;

        find(root, 0, l, r);

        int rows = 1005;   // Safe limit (Tree height <= 1000)

        vector<vector<vector<int>>> positive(r + 1,
                        vector<vector<int>>(rows));

        vector<vector<vector<int>>> negative(abs(l) + 1,
                        vector<vector<int>>(rows));

        queue<TreeNode*> q;
        queue<pair<int,int>> info; // {row,col}

        q.push(root);
        info.push({0,0});

        while(!q.empty())
        {
            TreeNode* temp = q.front();
            q.pop();

            int row = info.front().first;
            int col = info.front().second;
            info.pop();

            if(col >= 0)
                positive[col][row].push_back(temp->val);
            else
                negative[abs(col)][row].push_back(temp->val);

            if(temp->left)
            {
                q.push(temp->left);
                info.push({row+1,col-1});
            }

            if(temp->right)
            {
                q.push(temp->right);
                info.push({row+1,col+1});
            }
        }

        vector<vector<int>> ans;

        // Negative Columns
        for(int col = negative.size()-1; col > 0; col--)
        {
            vector<int> temp;

            for(int row=0; row<rows; row++)
            {
                sort(negative[col][row].begin(),
                     negative[col][row].end());

                for(int x : negative[col][row])
                    temp.push_back(x);
            }

            if(!temp.empty())
                ans.push_back(temp);
        }

        // Positive Columns
        for(int col=0; col<positive.size(); col++)
        {
            vector<int> temp;

            for(int row=0; row<rows; row++)
            {
                sort(positive[col][row].begin(),
                     positive[col][row].end());

                for(int x : positive[col][row])
                    temp.push_back(x);
            }

            if(!temp.empty())
                ans.push_back(temp);
        }

        return ans;
    }
};