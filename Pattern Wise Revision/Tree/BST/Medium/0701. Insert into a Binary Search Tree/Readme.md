# 📝 LeetCode 701 — Insert into a Binary Search Tree

### 🔗 GFG Equivalent — **BST Insert**

[GFG — BST Insert](https://www.geeksforgeeks.org/problems/insert-a-node-in-a-bst/1?utm_source=chatgpt.com)

> **GFG ka “BST Insert” aur LeetCode 701 “Insert into a Binary Search Tree” essentially same problem hain.**
> Dono mein given BST mein ek new value insert karni hai while maintaining BST property.

### 🔗 LeetCode 701

[LeetCode 701 — Insert into a Binary Search Tree](https://leetcode.com/problems/insert-into-a-binary-search-tree/?utm_source=chatgpt.com)

---

# Problem Statement

Given the root of a **Binary Search Tree (BST)** and a value `key/val`, insert the new value into the BST.

After insertion, the tree must still satisfy the **BST property**.

### BST Property

```text
Left subtree < Root < Right subtree
```

---

# Example

Given:

```text
        4
       / \
      2   7
     / \
    1   3
```

Insert:

```text
val = 5
```

### Step 1

Compare with `4`:

```text
5 > 4
```

Go right.

### Step 2

Compare with `7`:

```text
5 < 7
```

Go left.

`7`'s left is `NULL`, so insert `5`.

### Final Tree

```text
        4
       / \
      2   7
     / \  /
    1   3 5
```

---

### 🧠 Memory Trick

> **Smaller → Left, Greater → Right, NULL → Insert.**

---

# Recursive Approach

Your original solution is:

```cpp
class Solution {
public:
    Node* insert(Node* root, int key) {

        if(!root) {
            return new Node(key);
        }

        if(key < root->data) {
            root->left = insert(root->left, key);
        }
        else {
            root->right = insert(root->right, key);
        }

        return root;
    }
};
```

---

# Understand the Base Case

```cpp
if(!root) {
    return new Node(key);
}
```

This means:

> **We found the empty position where the new node should be inserted.**

Example:

```text
        2
       / \
      1   3
           \
           NULL
```

Insert `4`.

At node `3`:

```text
4 > 3
```

So:

```cpp
root->right = insert(root->right, 4);
```

Here:

```text
root->right = NULL
```

Therefore:

```cpp
insert(NULL, 4)
```

creates:

```text
4
```

and returns it.

---

# Why `root->left = insert(...)`?

Suppose:

```text
        5
       /
      3
```

Insert `2`.

Since:

```text
2 < 5
```

we go left:

```cpp
root->left = insert(root->left, key);
```

Eventually we reach `NULL` and create `2`.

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

### Important idea

The recursive function:

1. Finds the position.
2. Creates the new node.
3. Returns the modified subtree.
4. Connects that subtree back to the parent.

---

# Why `root->right = insert(...)`?

Same logic for the right side.

Example:

```text
        5
         \
          7
```

Insert `8`.

```text
8 > 5 → RIGHT
8 > 7 → RIGHT
```

Eventually:

```text
7->right = 8
```

Result:

```text
        5
         \
          7
           \
            8
```

---

# Why `return root`?

This line:

```cpp
return root;
```

returns the current root of the modified subtree.

For example:

```text
insert(3, 4)
```

may modify:

```text
3
 \
  4
```

but the root of this subtree is still:

```text
3
```

So it returns `3` to its parent.

Eventually the original root is returned.

---

# Complete Recursive Dry Run

Input:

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


### Call 1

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

Move to `3`.



### Call 2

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

`3->right` is `NULL`.



### Call 3

```text
root = NULL
key = 4
```

Base case:

```cpp
return new Node(4);
```

Now node `4` is created.



### Returning Back

At node `3`:

```cpp
3->right = 4;
```

Tree:

```text
3
 \
  4
```

Return `3`.

At node `2`:

```cpp
2->right = 3;
```

Final:

```text
        2
       / \
      1   3
           \
            4
```

Return root `2`.

---
---
---


# Iterative Approach (Optimal Space)

Your recursive solution has:

```text
Time  = O(H)
Space = O(H)
```

We can keep the same time complexity but remove recursion.

```cpp
class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {

        if(root == NULL)
            return new TreeNode(val);

        TreeNode* curr = root;

        while(true) {

            if(val < curr->val) {

                if(curr->left == NULL) {
                    curr->left = new TreeNode(val);
                    break;
                }

                curr = curr->left;
            }
            else {

                if(curr->right == NULL) {
                    curr->right = new TreeNode(val);
                    break;
                }

                curr = curr->right;
            }
        }

        return root;
    }
};
```

---

# Why `while(true)`?

```cpp
while(true)
```

means:

> Keep searching until we explicitly stop the loop using `break`.

We don't know beforehand how many levels we need to traverse.

Example:

```text
        8
       /
      5
     /
    3
   /
  1
```

To insert `0`:

```text
0 < 8 → LEFT
0 < 5 → LEFT
0 < 3 → LEFT
0 < 1 → LEFT
NULL → INSERT
```

So we use:

```cpp
while(true)
```

and stop when the empty position is found:

```cpp
break;
```

---

# Iterative Dry Run

Tree:

```text
        4
       / \
      2   7
     / \
    1   3
```

Insert:

```text
5
```

Initially:

```cpp
curr = root;
```

So:

```text
curr = 4
```

### At 4

```text
5 < 4 ❌
```

Go right:

```text
curr = 7
```

### At 7

```text
5 < 7 ✅
```

Go left.

Check:

```text
7->left == NULL
```

Create:

```cpp
curr->left = new TreeNode(5);
```

Final:

```text
        4
       / \
      2   7
     / \  /
    1   3 5
```

Then:

```cpp
break;
```

Loop stops.

---

# Recursive vs Iterative

| Approach      |   Time | Extra Space | Recommendation     |
| ------------- | -----: | ----------: | ------------------ |
| Recursive     | `O(H)` |      `O(H)` | Easy to understand |
| **Iterative** | `O(H)` |    **O(1)** | ⭐ Optimal          |

Where `H` = height of BST.

### Balanced BST

```text
Time = O(log N)
```

### Skewed BST

```text
Time = O(N)
```

---

# Why Can't Time Be Better Than `O(H)`?

We have to reach the correct insertion position.

If the tree is:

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
```

and we want to insert `6`, we have to follow:

```text
1 → 2 → 3 → 4 → 5
```

So in the worst case:

```text
O(H) = O(N)
```

Therefore, **`O(H)` time is optimal** for this operation.
