# 📝 LeetCode 450 — Delete Node in a BST

### 🔗 GFG Equivalent — Delete a Node from BST

[GFG — Delete a Node from BST](https://www.geeksforgeeks.org/problems/delete-a-node-from-bst/1?utm_source=chatgpt.com)

> **GFG “Delete a Node from BST” and LeetCode 450 “Delete Node in a BST” are essentially the same problem.**
> In both, we have to delete a given value from a BST while maintaining the BST property.

### 🔗 LeetCode 450

[LeetCode 450 — Delete Node in a BST](https://leetcode.com/problems/delete-node-in-a-bst/?utm_source=chatgpt.com)

---

# Problem Statement

Given the root of a **Binary Search Tree (BST)** and an integer `key`, delete the node having value `key`.

If the key does not exist, **do nothing**.

Return the root of the modified BST.

### BST Property

```text
Left subtree < Root < Right subtree
```

After deletion, this property must still be maintained.

---

# Main Pattern

Deletion in BST has **4 important cases**:

```text
                 Find key
                    ↓
          ┌─────────┴─────────┐
          ↓                   ↓
       Not Found           Key Found
          ↓                   ↓
       No change       ┌──────┼──────┐
                       ↓      ↓      ↓
                     Leaf  1 Child  2 Children
                       ↓      ↓      ↓
                     NULL   Child  Predecessor
```

### 🧠 Memory Trick

> **BST Delete = Search → 0 child / 1 child / 2 children**

---

# First: Find the Node

Your code:

```cpp
if(root == NULL)
    return NULL;
```

If we reach `NULL`, the key doesn't exist.

So nothing needs to be deleted.


# Key is on the Left

```cpp
if(root->val > key) {
    root->left = deleteNode(root->left, key);
    return root;
}
```

Because:

```text
key < root->val
```

the key can only be in the **left subtree**.


# Key is on the Right

```cpp
else if(root->val < key) {
    root->right = deleteNode(root->right, key);
    return root;
}
```

Because:

```text
key > root->val
```

the key can only be in the **right subtree**.

---

# Key Found

If neither condition is true:

```cpp
root->val == key
```

Now we have to delete this node.


## Case 1 — Leaf Node 🌱

A leaf has:

```text
left = NULL
right = NULL
```

Example:

```text id="e9bbt4"
        50
       /  \
     30    70
```

Delete `30`.

`30` has no children.

```cpp
if(root->left == NULL && root->right == NULL) {
    delete root;
    return NULL;
}
```

### Why return `NULL`?

Because the parent's pointer should now point to nothing.

Before:

```text
50
/
30
```

After:

```text
50
/
NULL
```



## Case 2 — Only Left Child

Example:

```text id="x9xj6t"
       50
       /
      30
     /
    20
```

Delete `30`.

`30` has:

```text
left = 20
right = NULL
```

So we replace `30` with its child `20`.

```cpp
else if(root->right == NULL) {

    TreeNode* temp = root->left;

    delete root;

    return temp;
}
```

### Before

```text id="m7txq5"
      50
      /
     30
    /
   20
```

### After

```text id="3v3dys"
      50
      /
     20
```


## Case 3 — Only Right Child

Example:

```text id="jknjz5"
50
 \
  70
    \
     80
```

Delete `70`.

`70` has only a right child:

```text
right = 80
```

So replace `70` with `80`.

```cpp
else if(root->left == NULL) {

    TreeNode* temp = root->right;

    delete root;

    return temp;
}
```

### Before

```text id="s6s0tv"
50
 \
  70
    \
     80
```

### After

```text id="8lkw0j"
50
 \
  80
```


## Case 4 — Two Children ⭐

This is the most important case.

Example:

```text id="f9pvkq"
        50
       /  \
     30    70
    / \    / \
   20 40  60 80
```

Suppose we delete:

```text id="cmy3qg"
50
```

`50` has:

```text
left  = 30
right = 70
```

We cannot simply delete it because we would disconnect two subtrees.

So we need a replacement.

## Which Node Do We Use?

Your code uses the **Inorder Predecessor**.

### Inorder Predecessor

> The **largest value in the left subtree**.

To find it:

```text id="6ph5no"
Go LEFT once
       ↓
Then keep going RIGHT
       ↓
Rightmost node = predecessor
```

For:

```text id="u7b9j4"
        50
       /  \
     30    70
    / \
   20 40
       \
        45
```

Left subtree:

```text id="yy1m07"
       30
      /  \
     20   40
           \
            45
```

Rightmost node:

```text id="4yg5in"
45
```

So:

```text id="6vhz0y"
Predecessor = 45
```

## Finding the Predecessor

Your code:

```cpp
TreeNode* child = root->left;
TreeNode* parent = root;

while(child->right) {
    parent = child;
    child = child->right;
}
```

### Example

```text id="6lq3h5"
        50
       /
     30
       \
        40
          \
           45
```

Initially:

```text id="32j9gi"
child = 30
parent = 50
```

First iteration:

```text id="w8f3sf"
parent = 30
child = 40
```

Second iteration:

```text id="s1h0gm"
parent = 40
child = 45
```

Now:

```text id="5y2u2o"
child->right == NULL
```

Stop.

Therefore:

```text id="wm3z2x"
child  = 45  ← predecessor
parent = 40  ← predecessor's parent
```

## Why `root != parent`?

This is an important edge case.

There are **two possibilities**.

## Case A — Predecessor is Direct Left Child

Example:

```text id="7n4n2r"
      80
     /  \
   60    90
```

Here:

```text id="b5w4d9"
root = 80
child = 60
parent = 80
```

Therefore:

```cpp
root != parent
```

is:

```text
80 != 80 → false
```

So the `else` case executes.


## Case B — Predecessor is Deeper

Example:

```text id="iy6pna"
        50
       /  \
     30    70
       \
        40
          \
           45
```

Here:

```text id="w7kqk2"
root   = 50
parent = 40
child  = 45
```

Therefore:

```cpp
root != parent
```

is:

```text
50 != 40 → true
```

So the `if` case executes.

### Easy Trick

> **Predecessor direct left child → `root == parent`**
> **Predecessor somewhere deeper → `root != parent`**

---

# Case A — `root != parent`

Your code:

```cpp
if(root != parent) {

    parent->right = child->left;

    child->left = root->left;
    child->right = root->right;

    delete root;

    return child;
}
```

Let's understand each line.


## Line 1

```cpp
parent->right = child->left;
```

Why?

Suppose:

```text id="e3a5pw"
       50
      /
    30
      \
       40
         \
          45
```

`45` is predecessor.

Suppose `45` has a left child:

```text id="wn9u5f"
45
/
42
```

When we remove `45` from its old position, `42` must not be lost.

So:

```cpp
parent->right = child->left;
```

connects `42` to `40`.


## Move Predecessor to Root's Position

```cpp
child->left = root->left;
child->right = root->right;
```

So predecessor becomes the new root of this subtree.

Before:

```text id="g7ftad"
        50
       /  \
     30    70
       \
        40
          \
           45
```

After replacing `50` with `45`:

```text id="cb9a8r"
        45
       /  \
     30    70
       \
        40
```

Then:

```cpp
delete root;
```

deletes `50`.

# Case B — `root == parent`

Example:

```text id="8f5k1v"
        50
       /  \
     30    70
    / \    / \
   20 40  60 80
```

Delete `50`.

Left subtree ka greatest:

```text id="i8y55h"
40
```

Here `40` is the **direct left child** of `50`.

So:

```text id="1w7j3k"
root = 50
parent = 50
child = 40
```

Therefore:

```cpp
if(root != parent)
```

is false.

`else`:

```cpp
else {
    child->right = root->right;

    delete root;

    return child;
}
```

Before:

```text id="8krk0e"
        50
       /  \
     30    70
    / \
   20 40
```

After:

```text id="g4k0hf"
        40
       /  \
     30    70
    /
   20
```

Notice:

* `40` already has no right child.
* So we simply connect `40->right = 70`.
* `40` becomes the new root.

---

# Complete Code 

```cpp
class Solution {
public:

    TreeNode* deleteNode(TreeNode* root, int key) {

        // Key not found
        if(root == NULL)
            return NULL;

        // Key is in left subtree
        if(root->val > key) {

            root->left = deleteNode(root->left, key);

            return root;
        }

        // Key is in right subtree
        else if(root->val < key) {

            root->right = deleteNode(root->right, key);

            return root;
        }

        // root->val == key
        else {

            // Case 1: Leaf node
            if(root->left == NULL && root->right == NULL) {

                delete root;

                return NULL;
            }

            // Case 2: Only left child
            else if(root->right == NULL) {

                TreeNode* temp = root->left;

                delete root;

                return temp;
            }

            // Case 3: Only right child
            else if(root->left == NULL) {

                TreeNode* temp = root->right;

                delete root;

                return temp;
            }

            // Case 4: Two children
            else {

                // Find inorder predecessor
                // = greatest node in left subtree

                TreeNode* child = root->left;
                TreeNode* parent = root;

                while(child->right) {

                    parent = child;
                    child = child->right;
                }

                // Predecessor is deeper in left subtree
                if(root != parent) {

                    // Remove predecessor from old position
                    parent->right = child->left;

                    // Move predecessor to root's position
                    child->left = root->left;
                    child->right = root->right;

                    delete root;

                    return child;
                }

                // Predecessor is direct left child
                else {

                    child->right = root->right;

                    delete root;

                    return child;
                }
            }
        }
    }
};
```

---

# Dry Run

Consider:

```text id="w7xq9r"
        50
       /  \
     30    70
    / \    / \
   20 40  60 80
       \
        45
```

Delete:

```text id="l8st6j"
50
```

### Step 1 — 50 found

```text id="f5lqq9"
root->val == key
```

It has two children.


### Step 2 — Find predecessor

Go left:

```text id="1b5mwj"
50 → 30
```

Then keep going right:

```text id="6ocb6g"
30 → 40 → 45
```

So:

```text id="9bhp7m"
child = 45
parent = 40
```


### Step 3

```text id="wm7psq"
root != parent

50 != 40
```

True.

### Step 4

Remove `45` from its old position:

```cpp
parent->right = child->left;
```

If `45->left == NULL`:

```text id="7td0iv"
40->right = NULL
```


### Step 5

Connect `45`:

```cpp
child->left = root->left;
child->right = root->right;
```

Final:

```text id="r9o8xw"
        45
       /  \
     30    70
    / \    / \
   20 40  60 80
```

`50` is deleted.


# Why Inorder Predecessor Works

For a BST:

```text id="d7uy4r"
All values in LEFT subtree < root < All values in RIGHT subtree
```

The **largest value in the left subtree** is the closest smaller value to the deleted node.

Therefore, it can safely replace the deleted node.

```text id="y5wq3n"
             50
            /  \
       smaller  greater
           ↑
       45 = largest
       value < 50
```

This keeps the BST valid.

---

# 18. Complexity

Let `H` = height of the BST.

### Searching

```text id="f2w8ly"
O(H)
```

### Finding predecessor

```text id="9yqv0w"
O(H)
```

Overall:

```text id="l90i2v"
Time = O(H)
```

For a balanced BST:

```text id="p4pmy9"
O(log N)
```

For a skewed BST:

```text id="a8l9fi"
O(N)
```

### Space

Your solution is recursive:

```text id="1v2k87"
Space = O(H)
```

because of the recursion stack.
