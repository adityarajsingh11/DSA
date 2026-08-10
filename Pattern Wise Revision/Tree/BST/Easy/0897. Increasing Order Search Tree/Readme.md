# LeetCode 897 — Increasing Order Search Tree

[LeetCode 897 – Increasing Order Search Tree](https://leetcode.com/problems/increasing-order-search-tree/?utm_source=chatgpt.com)

# Problem Statement

You are given the root of a **Binary Search Tree (BST)**.

You have to rearrange the tree so that:

1. Every node has **no left child**.
2. Every node has **at most one child**, and that child is the **right child**.
3. The nodes appear in **increasing order**.
4. The order of nodes should be the same as the **inorder traversal** of the original BST.

---

# Understand the Question First

Suppose the input tree is:

```text
        5
       / \
      3   6
     / \   \
    2   4   8
```

Because this is a BST:

```text
Left < Root < Right
```

Its inorder traversal is:

```text
Left → Root → Right
```

So:

```text
2 → 3 → 4 → 5 → 6 → 8
```

We have to convert the tree into:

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
         \
          8
```

Notice:

* `2.left = NULL`
* `3.left = NULL`
* `4.left = NULL`
* ...
* Every next node is connected using `right`.

---

## Key observation

> **Inorder traversal of a BST always gives values in sorted increasing order.**

Therefore, we don't need to sort anything.

---

# Why Inorder Traversal?

For this BST:

```text
        5
       / \
      3   6
     / \   \
    2   4   8
```

### Inorder:

```text
Left → Root → Right

2 → 3 → 4 → 5 → 6 → 8
```

This is already increasing.

So we can directly build:

```text
2 → 3 → 4 → 5 → 6 → 8
```

using the `right` pointers.

---

# Understand the Two Important Pointers

We use:

```cpp
TreeNode* dummy;
TreeNode* curr;
```

## `dummy`

```cpp
TreeNode* dummy = new TreeNode(-1);
```

`dummy` is a **temporary node**.

It makes the first connection easy.

Initially:

```text
dummy
  |
  ↓
 NULL
```

After building:

```text
dummy → 2 → 3 → 4 → 5
```

We don't want to return `dummy`.

So:

```cpp
return dummy->right;
```

returns:

```text
2
```

---

# What is `curr`?

`curr` means:

> **The last node of the newly constructed tree.**

Initially:

```cpp
TreeNode* curr = dummy;
```

So:

```text
dummy
  ↑
 curr
```

Suppose we process node `2`.

Then:

```cpp
curr->right = root;
```

gives:

```text
dummy → 2
```

Then:

```cpp
curr = root;
```

Now:

```text
dummy → 2
          ↑
         curr
```

When node `3` comes:

```text
curr = 2
root = 3
```

So:

```cpp
curr->right = root;
```

gives:

```text
dummy → 2 → 3
              ↑
             curr
```

---

# Why `TreeNode*& curr`?

This is important.

We wrote:

```cpp
void inorder(TreeNode* root, TreeNode*& curr)
```

instead of:

```cpp
void inorder(TreeNode* root, TreeNode* curr)
```

because we want:

```cpp
curr = root;
```

inside the recursive function to update the **same `curr` pointer**.

### Without reference

```cpp
TreeNode* curr
```

A copy of the pointer is passed.

### With reference

```cpp
TreeNode*& curr
```

The original pointer is modified.

So:

```text
curr = dummy
     ↓
visit 2
     ↓
curr = 2
     ↓
visit 3
     ↓
curr = 3
     ↓
visit 4
     ↓
curr = 4
```

This allows us to continuously build the new tree.

---

# Dry Run

Let's use:

```text
        5
       / \
      3   6
     / \   \
    2   4   8
```

Inorder:

```text
2 → 3 → 4 → 5 → 6 → 8
```

Initially:

```text
dummy = -1
curr = dummy
```

Diagram:

```text
dummy
  |
  ↓
NULL
```

## 🟢 Step 1 — Visit Node 5

We start:

```cpp
inorder(5, curr);
```

Since inorder means left first:

```cpp
inorder(3, curr);
```

Then:

```cpp
inorder(2, curr);
```

Then node `2` has no left:

```cpp
inorder(NULL, curr);
```

Return.

Now we process **2**.


## 🟢 Step 2 — Process Node 2

Current:

```text
root = 2
curr = dummy
```

### First:

```cpp
root->left = NULL;
```

Node 2 has no left anyway.

### Second:

```cpp
curr->right = root;
```

So:

```text
dummy → 2
```

### Third:

```cpp
curr = root;
```

Now:

```text
dummy → 2
          ↑
         curr
```

## 🟢 Step 3 — Process Node 3

Now recursion returns to node `3`.

Current:

```text
root = 3
curr = 2
```

### Remove left

```cpp
root->left = NULL;
```

So node 3 no longer points to node 2.

### Connect

```cpp
curr->right = root;
```

Since:

```text
curr = 2
root = 3
```

we get:

```text
dummy → 2 → 3
```

### Update `curr`

```cpp
curr = root;
```

Now:

```text
dummy → 2 → 3
              ↑
             curr
```


## 🟢 Step 4 — Process Node 4

Node `3`'s right subtree contains `4`.

So:

```text
root = 4
curr = 3
```

Connect:

```cpp
curr->right = root;
```

Result:

```text
dummy → 2 → 3 → 4
                  ↑
                 curr
```

Then:

```cpp
curr = 4;
```


## 🟢 Step 5 — Process Node 5

Now recursion returns to root `5`.

Current:

```text
root = 5
curr = 4
```

Connect:

```text
4 → 5
```

Result:

```text
dummy → 2 → 3 → 4 → 5
```

Then:

```text
curr = 5
```



## 🟢 Step 6 — Process Node 6

Now right subtree of `5`:

```text
root = 6
curr = 5
```

Connect:

```text
5 → 6
```

Result:

```text
dummy → 2 → 3 → 4 → 5 → 6
```

Then:

```text
curr = 6
```



## 🟢 Step 7 — Process Node 8

Node `6`'s right subtree contains `8`.

Current:

```text
root = 8
curr = 6
```

Connect:

```text
6 → 8
```

Final:

```text
dummy → 2 → 3 → 4 → 5 → 6 → 8
```

## Final Answer

We return:

```cpp
return dummy->right;
```

So the actual answer is:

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
         \
          8
```

---


# What Happens to the Original Tree?

Initially:

```text
        5
       / \
      3   6
     / \   \
    2   4   8
```

We reuse the **same nodes**.

We don't create new nodes for `2, 3, 4, 5, 6, 8`.

We only change their pointers.

### Before

```text
3
/
2
```

### After

```text
2 → 3
```

Similarly:

```text
3 → 4 → 5 → 6 → 8
```

This is why the solution is called **in-place tree manipulation**.

---

# Why Do We Set `root->left = NULL`?

Suppose we didn't do:

```cpp
root->left = NULL;
```

Then some old tree connections would remain.

For example:

```text
        3
       /
      2
```

We want:

```text
2 → 3
```

not:

```text
2 → 3
↑   |
└───
```

The final structure must have:

```text
Every node's left = NULL
```

Therefore:

```cpp
root->left = NULL;
```

is necessary.

---

# Why Don't We Need Sorting?

You might think:

```text
BST
 ↓
Store values in vector
 ↓
Sort
 ↓
Build tree
```

But that's unnecessary.

BST already gives:

```text
Inorder → Sorted
```

So:

```text
BST
 ↓
Inorder
 ↓
2 3 4 5 6 8
```

is enough.

---

# Why Do We Need `dummy`?

Without dummy, we would need special handling for the first node:

```cpp
if(head == NULL)
    head = root;
else
    curr->right = root;
```

Using dummy makes the code simpler.

Initially:

```text
dummy → NULL
```

Then every node can use the same operation:

```cpp
curr->right = root;
curr = root;
```

At the end:

```text
dummy → 2 → 3 → 4 → 5
```

We simply return:

```cpp
dummy->right
```

---

# 18. Complexity

Let `N` = number of nodes.

### Time

Every node is visited once:

```text
O(N)
```

### Extra Space

The recursion stack uses:

```text
O(H)
```

where `H` is the height of the tree.

For a balanced BST:

```text
O(log N)
```

For a skewed BST:

```text
O(N)
```

No extra array/vector is used.
