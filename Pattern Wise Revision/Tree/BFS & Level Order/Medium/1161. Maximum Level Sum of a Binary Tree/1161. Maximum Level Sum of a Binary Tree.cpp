class Solution {
public:
    int maxLevelSum(TreeNode* root) {

        queue<TreeNode*> q;
        q.push(root);

        int level = 1;              // current level
        int ansLevel = 1;           // max sum wala level
        long long maxSum = LLONG_MIN;

        while(!q.empty()){

            int size = q.size();    // current level ke nodes
            long long sum = 0;

            for(int i = 0; i < size; i++){

                TreeNode* node = q.front();
                q.pop();

                sum += node->val;   // level sum

                if(node->left)
                    q.push(node->left);

                if(node->right)
                    q.push(node->right);
            }

            // agar current level ka sum bada hai
            if(sum > maxSum){
                maxSum = sum;
                ansLevel = level;
            }

            level++;                // next level
        }

        return ansLevel;
    }
};