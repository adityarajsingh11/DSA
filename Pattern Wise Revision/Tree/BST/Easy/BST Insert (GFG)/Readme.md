# 📝 GFG — BST Insert

[GFG: BST Insert](https://www.geeksforgeeks.org/problems/insert-a-node-in-a-bst/1?utm_source=chatgpt.com)

# Problem Statement

Given the **root of a Binary Search Tree (BST)** and an integer `key`, insert a new node containing `key` into the BST.

Return the **root of the modified BST**.

### Important Conditions

* All existing nodes have **distinct values**.
* `key` is **not already present** in the BST.
* BST property must remain valid after insertion.

---

# What is BST?

For every node:

```text
Left subtree < Root < Right subtree
```

Example:

```text
        2
       / \
      1   3
```

If we want to insert:

```text
key = 4
```

Start at `2`:

```text
4 > 2
```

So go right.

At `3`:

```text
4 > 3
```

Go right.

Right of `3` is `NULL`.

So insert `4` there.

Final tree:

```text
        2
       / \
      1   3
           \
            4
```


### 🧠 Memory Trick

> **Smaller → Left, Greater → Right, NULL → Insert.**

---

# Code

```cpp
class Solution {
public:
    Node* insert(Node* root, int key) {

        // Empty position found
        if(!root) {
            Node* temp = new Node(key);
            return temp;
        }

        // Key is smaller → go left
        if(key < root->data) {
            root->left = insert(root->left, key);
        }

        // Key is greater → go right
        else {
            root->right = insert(root->right, key);
        }

        // Return current root
        return root;
    }
};
```

## Understand the Base Case

```cpp
if(!root) {
    Node* temp = new Node(key);
    return temp;
}
```

This is the **most important part**.

When `root == NULL`, it means:

> We have found the empty position where the new node should be inserted.

For example:

```text
        2
       / \
      1   3
           \
            NULL
```

Insert:

```text
4
```

At `3`:

```text
4 > 3
```

So:

```cpp
root->right = insert(root->right, key);
```

`root->right` is `NULL`.

Therefore:

```cpp
insert(NULL, 4)
```

creates:

```text
4
```


## Why `root->left = insert(...)`?

This line is very important:

```cpp
root->left = insert(root->left, key);
```

Suppose:

```text
        5
       /
      3
```

and we insert:

```text
2
```

Since:

```text
2 < 5
```

we go left:

```cpp
root->left = insert(root->left, key);
```

Eventually:

```text
3
/
NULL
```

At `NULL`, we create:

```text
2
```

The recursive call returns the new node:

```text
2
```

Then:

```cpp
root->left = 2;
```

So:

```text
        5
       /
      3
     /
    2
```


## Why `root->right = insert(...)`?

Same concept.

Suppose:

```text
        5
       \
        7
```

Insert:

```text
8
```

Since:

```text
8 > 5
```

go right.

At `7`:

```text
8 > 7
```

go right again.

At `NULL`, create `8`.

Then:

```cpp
root->right = 8;
```

Final:

```text
        5
         \
          7
           \
            8
```

---

# Complete Dry Run

Given:

```text
root = [2, 1, 3]
key = 4
```

Tree:

```text
        2
       / \
      1   3
```

We want:

```text
4
```

## Step 1 — At Node 2

```text
root = 2
key = 4
```

Check:

```text
4 < 2 ❌
```

Therefore:

```cpp
root->right = insert(root->right, 4);
```

Now:

```text
root->right = 3
```

So call:

```text
insert(3, 4)
```

## Step 2 — At Node 3

```text
root = 3
key = 4
```

Check:

```text
4 < 3 ❌
```

Therefore:

```cpp
root->right = insert(root->right, 4);
```

Currently:

```text
3->right = NULL
```

So call:

```text
insert(NULL, 4)
```

## Step 3 — NULL Found

```cpp
if(!root)
```

is true.

Create:

```cpp
Node* temp = new Node(4);
```

Return:

```text
4
```


## Step 4 — Return to Node 3

The recursive call returned node `4`.

Therefore:

```cpp
root->right = insert(root->right, key);
```

becomes:

```cpp
3->right = 4;
```

Now:

```text
    3
     \
      4
```

Then:

```cpp
return root;
```

returns node `3`.

## Step 5 — Return to Node 2

The recursive call returned the modified subtree:

```text
3
 \
  4
```

So:

```cpp
2->right = 3;
```

Final tree:

```text
        2
       / \
      1   3
           \
            4
```

---

# 9. Dry Run Table

| Step | Current Node | Comparison     | Action          |
| ---- | -----------: | -------------- | --------------- |
| 1    |          `2` | `4 > 2`        | Go right        |
| 2    |          `3` | `4 > 3`        | Go right        |
| 3    |       `NULL` | Empty position | Create `4`      |
| 4    |          `3` | —              | `3->right = 4`  |
| 5    |          `2` | —              | Return root `2` |

Final:

```text
        2
       / \
      1   3
           \
            4
```

---

# Why Do We Return `root`?

At the end:

```cpp
return root;
```

This maintains the original tree structure.

Suppose:

```text
        5
       /
      3
     /
    1
```

After inserting `1`, recursive calls return back:

```text
insert(1)
   ↓
return 1
   ↓
3->left = 1
   ↓
return 3
   ↓
5->left = 3
   ↓
return 5
```

So finally we return the **original root**.

---

# The Most Important Concept

Understand this:

```cpp
root->left = insert(root->left, key);
```

and:

```cpp
root->right = insert(root->right, key);
```

The recursive function doesn't just **search** for the position.

It also **returns the modified subtree**.

### Example

Before:

```text
3
```

Insert `4`.

Recursive call:

```text
insert(NULL, 4)
```

returns:

```text
4
```

So:

```cpp
3->right = 4;
```

That's how the new node gets connected to the tree.

---

# Recursive Flow

For:

```text
        2
       / \
      1   3
```

Insert `4`:

```text
insert(2, 4)
      ↓
4 > 2
      ↓
insert(3, 4)
      ↓
4 > 3
      ↓
insert(NULL, 4)
      ↓
create 4
      ↓
return 4
      ↓
3->right = 4
      ↓
return 3
      ↓
2->right = 3
      ↓
return 2
```

---

# Why BST Property Makes This Easy

We don't need to search every node.

At each node, only **one direction** is possible.

```text
key < root
   ↓
LEFT

key > root
   ↓
RIGHT
```

For example, insert `4`:

```text
        2
       / \
      1   3
           \
            ?
```

We don't need to check node `1`.

Because:

```text
4 > 2
```

so `4` can only exist in the **right subtree**.

---

# Complexity

Let `H` = height of the BST.

### Time

We follow only one path:

```text
O(H)
```

For a balanced BST:

```text
O(log N)
```

For a skewed BST:

```text
O(N)
```

### Space

Recursive call stack:

```text
O(H)
```

Balanced:

```text
O(log N)
```

Skewed:

```text
O(N)
```
