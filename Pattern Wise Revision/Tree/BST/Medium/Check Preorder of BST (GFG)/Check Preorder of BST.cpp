// Method 1 : Recursive Approach

class Solution {
  public:
    void BST(vector<int> &arr,int &index,int lower,int upper,int N){
        
        if(index == N || arr[index] < lower || arr[index] > upper){
            return;
        }
        
        int value = arr[index++];
        BST(arr,index,lower,value,N);
        BST(arr,index,value,upper,N);
        
    }
    
    bool canRepresentBST(vector<int> &arr) {
        // code here
        
        int N = arr.size();
        int index = 0;
        BST(arr,index,INT_MIN,INT_MAX,N);
        
        return index == N;
        
        
    }
};

--------------------------------------------------------------------------------------------------------

// Method 2 : Iterative Approach

class Solution {
  public:
    bool canRepresentBST(vector<int> &arr) {
        // code here
        
        int N = arr.size();
        
        
        stack<int>lower;
         stack<int>upper;
         lower.push(INT_MIN);
         upper.push(INT_MAX);
         int left,right ;
         
         for(int i=0;i<N;i++){
             
             // If we find a node that is smaller than the allowed root, return false
             if(arr[i]<lower.top())
             return 0;
             
             while(arr[i]>upper.top()){
                 upper.pop();
                 lower.pop(); // range m lao
                 
             }
             
             left = lower.top();  //lower bound
             right = upper.top();  // upper bound
             lower.pop();
             upper.pop();
             
             // right side
             lower.push(arr[i]);
             upper.push(right);
             
             //left side
              lower.push(left);
             upper.push(arr[i]);
             
         }
         return 1;
        
    }
};