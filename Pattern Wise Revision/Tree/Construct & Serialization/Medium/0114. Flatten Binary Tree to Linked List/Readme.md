# LeetCode 114 — Flatten Binary Tree to Linked List

[LeetCode 114 – Flatten Binary Tree to Linked List](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/?utm_source=chatgpt.com)

# Problem Statement

Given the root of a binary tree, **flatten the tree into a linked list in-place**.

The linked list must follow the **same order as the preorder traversal** of the binary tree.

### Preorder

```text
Root → Left → Right
```

After flattening:

* Every node's `left` pointer must be `NULL`.
* Every node's `right` pointer must point to the next node in preorder.

---

# Example

### Input

```text
        1
       / \
      2   5
     / \   \
    3   4   6
```

### Preorder

```text
1 → 2 → 3 → 4 → 5 → 6
```

### Expected flattened tree

```text
1
 \
  2
   \
    3
     \
      4
       \
        5
         \
          6
```

So the final structure is basically:

```text
1 → 2 → 3 → 4 → 5 → 6
```

with every `left = NULL`.

---

# Main Observation

The final linked list must follow **preorder**.

So for a node:

```text
        root
        /  \
       L    R
```

we want:

```text
root → L → R
```

Therefore, if `root` has a left subtree, we need to put that left subtree **between `root` and its original right subtree**.

---

# Important Transformation

Suppose we have:

```text
        1
       / \
      2   5
     / \
    3   4
```

Preorder should be:

```text
1 → 2 → 3 → 4 → 5
```

Currently:

```text
1 → 5
```

through the right pointer.

We need:

```text
1 → 2 → 3 → 4 → 5
```

So we perform:

### Step 1

Find the **rightmost node of the left subtree**.

```text
        1
       / \
      2   5
     / \
    3   4
```

Rightmost node of left subtree:

```text
4
```

### Step 2

Connect original right subtree after `4`.

```text
4 → 5
```

Now:

```text
        1
       /
      2
     / \
    3   4
         \
          5
```

### Step 3

Move the left subtree to the right.

```text
root->right = root->left;
```

Now:

```text
        1
         \
          2
         / \
        3   4
             \
              5
```

### Step 4

Remove the left pointer.

```cpp
root->left = NULL;
```

Now:

```text
1
 \
  2
   \
    4
     \
      5
```

The remaining nodes are processed similarly.

---

# The Core Idea

Whenever `root->left` exists:

```text
1. Find rightmost node of left subtree.

2. Connect original right subtree
   to that rightmost node.

3. Move left subtree to root's right.

4. Set root's left to NULL.

5. Move to root->right.
```

This is the entire logic of the solution.

---

#  Dry Run

Consider the standard example:

```text
        1
       / \
      2   5
     / \   \
    3   4   6
```

Preorder:

```text
1 → 2 → 3 → 4 → 5 → 6
```


## Initial State

```text
root = 1
```

Tree:

```text
        1
       / \
      2   5
     / \   \
    3   4   6
```

`root->left` exists.


## 🔵 Iteration 1 — `root = 1`

### Find rightmost node of left subtree

Left subtree:

```text
      2
     / \
    3   4
```

Rightmost node:

```text
4
```

So:

```cpp
curr = 4;
```

### Connect original right subtree

Original right subtree:

```text
5
 \
  6
```

Do:

```cpp
curr->right = root->right;
```

So:

```text
4 → 5
```

Tree:

```text
        1
       /
      2
     / \
    3   4
         \
          5
           \
            6
```

### Move left subtree to right

```cpp
root->right = root->left;
```

Now:

```text
        1
         \
          2
         / \
        3   4
             \
              5
               \
                6
```

### Remove left

```cpp
root->left = NULL;
```

Now:

```text
        1
         \
          2
         / \
        3   4
             \
              5
               \
                6
```

### Move root

```cpp
root = root->right;
```

Now:

```text
root = 2
```



## 🔵 Iteration 2 — `root = 2`

Current tree:

```text
        1
         \
          2
         / \
        3   4
             \
              5
               \
                6
```

Node `2` has a left child:

```text
3
```

Find rightmost node of left subtree:

```text
3
```

So:

```cpp
curr = 3;
```

Original right subtree of `2`:

```text
4 → 5 → 6
```

Attach it:

```cpp
curr->right = root->right;
```

Now:

```text
3 → 4
```

Move left to right:

```cpp
root->right = root->left;
```

So:

```text
2
 \
  3
   \
    4
     \
      5
       \
        6
```

Remove left:

```cpp
root->left = NULL;
```

Move:

```cpp
root = root->right;
```

Now:

```text
root = 3
```


## 🔵 Iteration 3 — `root = 3`

Current:

```text
1
 \
  2
   \
    3
     \
      4
       \
        5
         \
          6
```

Node `3` has:

```text
left = NULL
```

So:

```cpp
root = root->right;
```

Now:

```text
root = 4
```


## 🔵 Iteration 4 — `root = 4`

No left child.

```cpp
root = root->right;
```

Now:

```text
root = 5
```


## 🔵 Iteration 5 — `root = 5`

No left child.

```cpp
root = root->right;
```

Now:

```text
root = 6
```



## 🔵 Iteration 6 — `root = 6`

No left child.

```cpp
root = root->right;
```

Now:

```text
root = NULL
```

Loop ends.

---

# ✅ Final Result

```text
1
 \
  2
   \
    3
     \
      4
       \
        5
         \
          6
```

Preorder was:

```text
1 → 2 → 3 → 4 → 5 → 6
```

Flattened tree:

```text
1 → 2 → 3 → 4 → 5 → 6
```

✅ Correct.

---

#  Why Do We Find the Rightmost Node?

This is the **most important concept** in this problem.

Suppose:

```text
        1
       / \
      2   5
     / \
    3   4
```

Preorder:

```text
1 → 2 → 3 → 4 → 5
```

The left subtree ends at:

```text
4
```

So original right subtree:

```text
5
```

must be connected after:

```text
4
```

Therefore:

```cpp
curr->right = root->right;
```

---

#  Why `root->right = root->left`?

Because we want:

```text
Root → Left Subtree → Right Subtree
```

Example:

```text
1
```

should point to:

```text
2
```

not directly to:

```text
5
```

So:

```cpp
root->right = root->left;
```

---

# Why `root->left = NULL`?

The final flattened structure must be:

```text
1
 \
  2
   \
    3
```

There must be **no left pointers**.

Therefore:

```cpp
root->left = NULL;
```

---

# ⏱️ Complexity of Your Solution

### Space

```text
O(1)
```

No extra vector or recursion stack is used.

### Time

With this exact approach:

```text
Worst Case: O(N²)
```

because this part:

```cpp
while(curr->right)
    curr = curr->right;
```

may traverse multiple nodes repeatedly.
