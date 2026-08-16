# 📝 LeetCode 230 — Kth Smallest Element in a BST

### 🔗 LeetCode 230

[LeetCode 230 — Kth Smallest Element in a BST](https://leetcode.com/problems/kth-smallest-element-in-a-bst/?utm_source=chatgpt.com)

### 🔗 Related GFG Problem

[GFG — Kth Smallest Element in a BST](https://www.geeksforgeeks.org/problems/find-k-th-smallest-element-in-bst/1?utm_source=chatgpt.com)

> **Main pattern:** BST → Inorder Traversal → Sorted Order → Find Kth Element

---

# Problem Statement

Given the root of a **Binary Search Tree (BST)** and an integer `k`, return the **kth smallest value** in the BST.

### Example

```text
        5
       / \
      3   7
     / \
    2   4
```

If:

```text
k = 3
```

Inorder traversal:

```text
2 → 3 → 4 → 5 → 7
```

The:

```text
1st smallest = 2
2nd smallest = 3
3rd smallest = 4
```

Therefore:

```text
Answer = 4
```

---

# Main Observation

The most important BST property:

> **Inorder traversal of a BST gives elements in sorted/ascending order.**

```text
BST
 ↓
Inorder
 ↓
Sorted Order
 ↓
1st → 2nd → 3rd → ... → Kth
```

Therefore, if we perform inorder traversal and count the nodes, the node where `k == 0` is our answer.


### Memory Trick

> **“BST ka inorder sorted hota hai, so inorder mein Kth visited node = Kth smallest.”**

---

# Your Code

```cpp
class Solution {
public:

    void minElement(TreeNode* root, int &ans, int &k) {

        if(root == NULL) {
            return;
        }

        // Left
        minElement(root->left, ans, k);

        // Current
        k--;

        if(k == 0) {
            ans = root->val;
            return
        }

        // Right
        minElement(root->right, ans, k);
    }

    int kthSmallest(TreeNode* root, int k) {

        int ans = 0;

        minElement(root, ans, k);

        return ans;
    }
};
```

---

# Understanding `k`

Initially:

```cpp
k = 3;
```

We need the **3rd smallest** element.

During inorder traversal, every visited node means:

> We have found one more smallest element.

So:

```cpp
k--;
```

### Example

```text
Inorder:
2 → 3 → 4 → 5 → 7
```

Initially:

```text
k = 3
```

Visit `2`:

```text
k = 2
```

Visit `3`:

```text
k = 1
```

Visit `4`:

```text
k = 0
```

Therefore:

```text
4 = 3rd smallest
```

---

# Why `k--` Happens After Left?

Because inorder is:

```text
Left → Root → Right
```

So:

```cpp
minElement(root->left, ans, k);
```

first processes all smaller elements.

Then:

```cpp
k--;
```

means:

> Current node is the next smallest element.

---

# Dry Run 

Consider:

```text
        5
       / \
      3   7
     / \
    2   4
```

And:

```text
k = 3
ans = 0
```

Inorder:

```text
2 → 3 → 4 → 5 → 7
```



### Node `2`

Before:

```text
k = 3
```

Execute:

```cpp
k--;
```

Now:

```text
k = 2
```

Check:

```text
k == 0?
```

No.

So:

```text
ans = 0
```

### Node `3`

Before:

```text
k = 2
```

Decrease:

```text
k = 1
```

Check:

```text
k == 0?
```

No.


### Node `4`

Before:

```text
k = 1
```

Decrease:

```text
k = 0
```

Now:

```cpp
if(k == 0)
    ans = root->val;
```

Therefore:

```text
ans = 4
```


### Continue Traversal

Your code still calls:

```cpp
minElement(root->right, ans, k);
```

but `k` is already `0`.

At node `5`:

```text
k = -1
```

At node `7`:

```text
k = -2
```

`ans` remains:

```text
4
```

So final answer:

```text
4
```

---

# 8. Dry Run Table

For `k = 3`:

| Node visited | `k` before | `k--` | `k == 0` | `ans` |
| -----------: | ---------: | ----: | -------- | ----: |
|            2 |          3 |     2 | ❌        |     0 |
|            3 |          2 |     1 | ❌        |     0 |
|            4 |          1 |     0 | ✅        |     4 |
|            5 |          0 |    -1 | ❌        |     4 |
|            7 |         -1 |    -2 | ❌        |     4 |

Final:

```text
answer = 4
```

---

# Why `ans` Is Passed by Reference?

Your function:

```cpp
void minElement(TreeNode* root, int &ans, int &k)
```

uses:

```cpp
int &ans
```

because when we find the kth element:

```cpp
ans = root->val;
```

we want this updated value to remain available in the original function:

```cpp
int kthSmallest(...)
```

So:

```text
Recursive function
       ↓
updates ans
       ↓
main function gets updated ans
```

---

# Why `k` Is Passed by Reference?

This is even more important.

We need the same `k` to be updated throughout the inorder traversal.

Example:

```text
k = 3
 ↓
visit 2 → k = 2
 ↓
visit 3 → k = 1
 ↓
visit 4 → k = 0
```

Therefore:

```cpp
int &k
```

means all recursive calls share the same `k`.

### Remember

```text
ans → stores answer
k   → keeps count
```

Both are updated across recursive calls, so both are passed by reference.

---

# Why No Vector?

We could do:

```text
Inorder
 ↓
[2, 3, 4, 5, 7]
 ↓
return arr[k-1]
```

But that requires storing all nodes.

Space:

```text
O(N)
```

Your approach directly counts during traversal:

```text
Inorder
 ↓
Count
 ↓
Kth node
```

No vector is required.

---

# Complexity of Your Solution

Every node can be visited.

### Time

```text
O(N)
```

### Space

Only recursion stack:

```text
O(H)
```

where `H` is the height of the tree.

For balanced tree:

```text
O(log N)
```

For skewed tree:

```text
O(N)
```

So:

```text
Time  = O(N)
Space = O(H)
```

---

# ⚠️ One Improvement to Your Code

Your solution is **correct**, but once we find the kth smallest element:

```cpp
if(k == 0) {
    ans = root->val;
}
```

we already know the answer.

But your code continues traversing:

```cpp
minElement(root->right, ans, k);
```

and `k` becomes negative.

It still works because `ans` doesn't change after `k` becomes negative, but we can optimize by **stopping early**.

A clean recursive version:

```cpp
class Solution {
public:

    bool minElement(TreeNode* root, int &ans, int &k) {

        if(root == NULL)
            return false;

        // Left
        if(minElement(root->left, ans, k))
            return true;

        // Current
        k--;

        if(k == 0) {
            ans = root->val;
            return true;
        }

        // Right
        return minElement(root->right, ans, k);
    }

    int kthSmallest(TreeNode* root, int k) {

        int ans = 0;

        minElement(root, ans, k);

        return ans;
    }
};
```

### Difference

Your code:

```text
Kth element found
       ↓
Still continues traversal
```

Optimized:

```text
Kth element found
       ↓
Immediately stop
```

Both are correct, but the second avoids unnecessary traversal.
