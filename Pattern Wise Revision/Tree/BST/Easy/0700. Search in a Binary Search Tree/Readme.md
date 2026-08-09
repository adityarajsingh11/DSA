# 📝 LeetCode 700 — Search in a Binary Search Tree

[LeetCode 700 – Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/?utm_source=chatgpt.com)

---

# Problem Statement

You are given the root of a **Binary Search Tree (BST)** and an integer `val`.

You have to search for the node whose value is equal to `val`.

### If found

Return the **subtree rooted at that node**.

### If not found

Return:

```cpp
NULL
```

---

# What is a BST?

A Binary Search Tree follows this rule:

```text
          Root
         /    \
        /      \
   Smaller    Greater
```

For every node:

```text
Left subtree  <  Node  <  Right subtree
```

Example:

```text
          8
        /   \
       3     10
      / \      \
     1   6      14
        / \
       4   7
```

---

# Main Observation 

Because this is a **BST**, we don't need to search the entire tree.

At every node, compare:

```text
val
  vs
root->val
```

### Case 1 — Equal

```text
val == root->val
```

We found the node.

```cpp
return root;
```


### Case 2 — Smaller

```text
val < root->val
```

BST property tells us:

```text
val must be in LEFT subtree
```

So:

```cpp
return searchBST(root->left, val);
```


### Case 3 — Greater

```text
val > root->val
```

BST property tells us:

```text
val must be in RIGHT subtree
```

So:

```cpp
return searchBST(root->right, val);
```

---

# Dry Run

Consider:

```text
          8
        /   \
       3     10
      / \
     1   6
        / \
       4   7
```

Search:

```text
val = 7
```


## Step 1

Current:

```text
root = 8
val = 7
```

Compare:

```text
7 < 8
```

Therefore:

```text
GO LEFT
```

```cpp
searchBST(3, 7);
```

## Step 2

Current:

```text
root = 3
val = 7
```

Compare:

```text
7 > 3
```

Therefore:

```text
GO RIGHT
```

```cpp
searchBST(6, 7);
```


## Step 3

Current:

```text
root = 6
val = 7
```

Compare:

```text
7 > 6
```

Go right:

```cpp
searchBST(7, 7);
```

## Step 4

Current:

```text
root = 7
val = 7
```

Now:

```text
7 == 7
```

Found! ✅

```cpp
return root;
```


## Search Path

The important part is that we only visited:

```text
8
↓
3
↓
6
↓
7
```

We did **not** visit:

```text
10
1
4
```

because the BST property allowed us to eliminate those subtrees.

---

# Iterative Solution

The same logic can be implemented without recursion:

```cpp
class Solution {
public:
    TreeNode* searchBST(TreeNode* root, int val) {

        while(root != NULL) {

            if(root->val == val)
                return root;

            if(val < root->val)
                root = root->left;
            else
                root = root->right;
        }

        return NULL;
    }
};
```

### Simple logic

```text
while root exists

    if target == root
        return root

    if target < root
        go left

    else
        go right

return NULL
```

---

# Recursive vs Iterative

|             | Recursive | Iterative |
| ----------- | --------- | --------- |
| Time        | O(H)      | O(H)      |
| Extra Space | O(H)      | O(1)      |
| Concept     | Easy      | Very Easy |
| Uses stack  | Yes       | No        |

`H` = height of the BST.

For a balanced BST:

```text
O(log N)
```

Worst case, if the BST is skewed:

```text
O(N)
```

---

# Why Is It O(H), Not O(N)?

Because we don't visit every node.

We only follow one path:

```text
Root
 ↓
Left / Right
 ↓
Left / Right
 ↓
...
```

The maximum number of nodes visited is the height of the tree.

Therefore:

```text
Time = O(H)
```
