# 📝 LeetCode 783 — Minimum Distance Between BST Nodes

### 🔗 GFG — Minimum Absolute Difference in BST

[GFG — Minimum Absolute Difference in BST](https://www.geeksforgeeks.org/problems/minimum-absolute-difference-in-bst-1665139652/1?utm_source=chatgpt.com)

### 🔗 LeetCode 783 — Minimum Distance Between BST Nodes

[LeetCode 783 — Minimum Distance Between BST Nodes](https://leetcode.com/problems/minimum-distance-between-bst-nodes/description/?utm_source=chatgpt.com)

> **LeetCode 783 and LeetCode 530 are the same problem.** LeetCode itself notes this, and the task is to find the minimum difference between the values of any two different BST nodes. ([LeetCode][1])

---

# Problem Statement

Given the root of a **Binary Search Tree (BST)**, find the **minimum absolute difference between the values of any two different nodes**.

Example:

```text
        4
       / \
      2   6
     / \
    1   3
```

Possible differences:

```text
2 - 1 = 1
3 - 2 = 1
4 - 3 = 1
6 - 4 = 2
```

Answer:

```text
1
```

---

# Main Observation

The most important BST property:

> **Inorder traversal of a BST gives values in sorted order.**

For:

```text
        4
       / \
      2   6
     / \
    1   3
```

Inorder:

```text
1 → 2 → 3 → 4 → 6
```

Now we only need to compare **adjacent elements**:

```text
2 - 1 = 1
3 - 2 = 1
4 - 3 = 1
6 - 4 = 2
```

Minimum:

```text
1
```

---

# Why Only Adjacent Nodes?

Suppose sorted values are:

```text
1  3  7  10
```

Minimum difference can only occur between adjacent values:

```text
3 - 1 = 2
7 - 3 = 4
10 - 7 = 3
```

Checking:

```text
7 - 1
10 - 1
10 - 3
```

is unnecessary because those gaps will always be greater than or equal to some adjacent gap.

Therefore:

> **After inorder traversal, only compare the current node with the previous node.**

---

# Optimized Solution

```cpp
class Solution {
public:

    void minDist(TreeNode* root, int &prev, int &ans) {

        if(!root)
            return;

        // Left
        minDist(root->left, prev, ans);

        // Current
        if(prev != INT_MIN)
            ans = min(ans, root->val - prev);

        // Current becomes previous
        prev = root->val;

        // Right
        minDist(root->right, prev, ans);
    }

    int minDiffInBST(TreeNode* root) {

        int prev = INT_MIN;
        int ans = INT_MAX;

        minDist(root, prev, ans);

        return ans;
    }
};
```

This is an **optimized solution** because you don't create an inorder vector.

---

# Understand `prev`

```cpp
int prev = INT_MIN;
```

`prev` stores:

> **The value of the previously visited node in inorder traversal.**

Example:

```text
Inorder:

1 → 3 → 5 → 8
```

While traversing:

```text
Current = 1
Previous = none
```

Then:

```text
Current = 3
Previous = 1

Difference = 3 - 1 = 2
```

Then:

```text
Current = 5
Previous = 3

Difference = 5 - 3 = 2
```

Then:

```text
Current = 8
Previous = 5

Difference = 8 - 5 = 3
```

---

# Why `int &prev`?

Your function:

```cpp
void minDist(TreeNode* root, int &prev, int &ans)
```

uses:

```cpp
int &prev
```

The `&` means **pass by reference**.

We need the same `prev` variable throughout the recursion.

For example:

```text
Visit 1
 ↓
prev = 1

Visit 3
 ↓
prev = 3

Visit 5
 ↓
prev = 5
```

The updated `prev` must be available to the next recursive call.

So:

```cpp
int &prev
```

means:

> **All recursive calls share and update the same `prev`.**

---

# `ans` Also Passed by Reference

You have:

```cpp
int &ans
```

because `ans` keeps changing during traversal.

Example:

```text
Initial:
ans = INT_MAX

After 3 - 1:
ans = 2

After 5 - 3:
ans = min(2, 2) = 2

After 8 - 5:
ans = min(2, 3) = 2
```

So the same `ans` needs to be updated across recursive calls.

---

# Why `prev != INT_MIN`?

Initially:

```cpp
prev = INT_MIN;
```

The first node doesn't have a previous node.

So we should **not calculate a difference** for the first node.

That's why:

```cpp
if(prev != INT_MIN)
```

is used.

### First node

```text
prev = INT_MIN
current = 1
```

Don't calculate:

```text
1 - INT_MIN ❌
```

Instead:

```text
prev = 1
```

Now the next node can be compared with `1`.

### Note

For **LeetCode 783 specifically**, node values are `0` to `10^5`, so `INT_MIN` cannot be a valid node value. ([LeetCode][1])

Therefore your sentinel approach is safe for this problem.

---

# Dry Run 

Consider:

```text
        4
       / \
      2   6
     / \
    1   3
```

### Step 1

```text
prev = INT_MIN
ans = INT_MAX
```

Inorder traversal:

```text
1 → 2 → 3 → 4 → 6
```


### Node = 1

```text
prev = INT_MIN
```

Condition:

```cpp
prev != INT_MIN
```

False.

So no difference.

Update:

```text
prev = 1
```

```text
ans = INT_MAX
```


### Node = 2

Now:

```text
prev = 1
current = 2
```

Calculate:

```text
2 - 1 = 1
```

Update:

```text
ans = min(INT_MAX, 1)
     = 1
```

Then:

```text
prev = 2
```

### Node = 3

```text
prev = 2
current = 3
```

Difference:

```text
3 - 2 = 1
```

Update:

```text
ans = min(1, 1)
     = 1
```

Then:

```text
prev = 3
```

### Node = 4

```text
prev = 3
current = 4
```

Difference:

```text
4 - 3 = 1
```

```text
ans = min(1, 1)
     = 1
```

Then:

```text
prev = 4
```


### Node = 6

```text
prev = 4
current = 6
```

Difference:

```text
6 - 4 = 2
```

```text
ans = min(1, 2)
     = 1
```

Then:

```text
prev = 6
```

### Final Answer

```text
1
```

---

# Dry Run Table

| Current |  Previous |  Difference |     `ans` |
| ------: | --------: | ----------: | --------: |
|       1 | `INT_MIN` |           — | `INT_MAX` |
|       2 |         1 | `2 - 1 = 1` |         1 |
|       3 |         2 | `3 - 2 = 1` |         1 |
|       4 |         3 | `4 - 3 = 1` |         1 |
|       6 |         4 | `6 - 4 = 2` |         1 |

Final:

```text
ans = 1
```

---

# Why `root->val - prev`?

Because inorder is sorted:

```text
prev <= current
```

Therefore:

```text
current - prev
```

is automatically non-negative.

So we don't need:

```cpp
abs(root->val - prev)
```

Your code:

```cpp
root->val - prev
```

is enough.

---

# What If We Used a Vector?

Another solution would be:

```text
Inorder
   ↓
[1, 2, 3, 4, 6]
   ↓
Loop
   ↓
Find minimum adjacent difference
```

That would require:

```text
Time  = O(N)
Space = O(N)
```

Your solution:

```text
Inorder
   ↓
prev + ans
   ↓
No vector
```

requires:

```text
Time  = O(N)
Space = O(H)
```

So your solution is **space optimized**.

---

# Complexity

Every node is visited exactly once.

### Time

```text
O(N)
```

### Space

Only recursion stack:

```text
O(H)
```

where `H` is height of the tree.

For balanced BST:

```text
O(log N)
```

For skewed tree:

```text
O(N)
```

### Final:

```text
Time  = O(N)
Space = O(H)
```
