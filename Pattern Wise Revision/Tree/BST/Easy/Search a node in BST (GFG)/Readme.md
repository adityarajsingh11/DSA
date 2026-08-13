# 📝 Search a Node in BST

### 🔗 GFG Question

[GFG — Search a node in BST](https://www.geeksforgeeks.org/problems/search-a-node-in-bst/1?utm_source=chatgpt.com)

### 🔗 LeetCode Equivalent — 700

[LeetCode 700 — Search in a Binary Search Tree](https://leetcode.com/problems/search-in-a-binary-search-tree/submissions/?envId=tree&envType=problem-list-v2&utm_source=chatgpt.com)

> **GFG “Search a node in BST” and LeetCode 700 “Search in a Binary Search Tree” use the same core BST-search pattern.**
> The only difference is the required return type: GFG asks for `true/false`, while LeetCode 700 returns the subtree rooted at the found node (or `null`). ([GeeksforGeeks][1])

---

# Problem Statement

Given the **root of a Binary Search Tree** and a `key`, determine whether the node with value `key` exists in the BST.

Return:

```text
true  → if key exists
false → if key doesn't exist
```

### Example

```text
        6
       / \
      2   8
         / \
        7   9
```

Search:

```text
key = 8
```

Output:

```text
true
```

Because `8` exists in the tree.

---

# Main BST Property

For every node:

```text
Left subtree < Root < Right subtree
```

Therefore, when searching for a value, we **do not need to search both sides**.

We can decide the direction using comparison.

```text
             root
              |
       ┌──────┴──────┐
       ↓             ↓
 key < root       key > root
       ↓             ↓
     LEFT          RIGHT
```

This is the main idea of the problem.

### 🧠 Memory Trick

> **Equal → Found, Smaller → Left, Greater → Right, NULL → False.**

---

# 4. Your Recursive Solution

```cpp
class Solution {
public:
    bool search(Node* root, int key) {

        if(root == NULL)
            return 0;

        if(root->data == key) {
            return 1;
        }

        if(root->data > key) {
            return search(root->left, key);
        }
        else {
            return search(root->right, key);
        }
    }
};
```

This is a correct and efficient solution.

---

# Step-by-Step Explanation

## Step 1 — Check NULL

```cpp
if(root == NULL)
    return 0;
```

If we reach `NULL`, it means the key does not exist.

So:

```text
NULL → false
```

## Step 2 — Check Current Node

```cpp
if(root->data == key)
    return 1;
```

If the current node contains the required value:

```text
key == root->data
```

we found it.

Return:

```cpp
true
```

## Step 3 — Key Is Smaller

Your code:

```cpp
if(root->data > key)
    return search(root->left, key);
```

Suppose:

```text
root = 8
key = 5
```

Since:

```text
5 < 8
```

and BST says:

```text
smaller values → left subtree
```

we search:

```cpp
root->left
```

### Why don't we search right?

Because every value in the right subtree is greater than `8`.

So `5` **cannot possibly be there**.



## Step 4 — Key Is Greater

```cpp
else {
    return search(root->right, key);
}
```

Suppose:

```text
root = 6
key = 8
```

Since:

```text
8 > 6
```

we go right.

```text
root->right
```

Again, we don't need to search the left subtree.

---

# Complete Dry Run

Tree:

```text
        6
       / \
      2   8
         / \
        7   9
```

Search:

```text
key = 9
```


## Step 1

Current:

```text
root = 6
key = 9
```

Compare:

```text
6 == 9 ❌
6 > 9  ❌
```

Therefore:

```text
9 > 6
```

Go right.

```text
        6
          \
           8
```

Call:

```cpp
search(root->right, 9)
```


## Step 2

Current:

```text
root = 8
key = 9
```

Compare:

```text
8 == 9 ❌
8 > 9  ❌
```

So:

```text
9 > 8
```

Go right.

```text
        8
          \
           9
```


## Step 3

Current:

```text
root = 9
key = 9
```

Check:

```cpp
root->data == key
```

```text
9 == 9 ✅
```

Return:

```text
true
```

---

# 10. Dry Run Table

| Current Node | Key | Comparison | Direction |
| -----------: | --: | ---------- | --------- |
|            6 |   9 | `9 > 6`    | Right     |
|            8 |   9 | `9 > 8`    | Right     |
|            9 |   9 | `9 == 9`   | Found ✅   |

Final:

```text
true
```

---

# Dry Run — Key Not Present

Same tree:

```text
        6
       / \
      2   8
         / \
        7   9
```

Search:

```text
key = 10
```

### At 6

```text
10 > 6
```

Go right.

### At 8

```text
10 > 8
```

Go right.

### At 9

```text
10 > 9
```

Go right.

But:

```text
9->right = NULL
```

So:

```cpp
if(root == NULL)
    return false;
```

Answer:

```text
false
```

---

# Recursion Flow

For `key = 9`:

```text
search(6, 9)
      ↓
9 > 6
      ↓
search(8, 9)
      ↓
9 > 8
      ↓
search(9, 9)
      ↓
9 == 9
      ↓
true
```

For a missing key:

```text
search(6, 10)
      ↓
search(8, 10)
      ↓
search(9, 10)
      ↓
search(NULL, 10)
      ↓
false
```

---

# Why Is This Better Than Normal Binary Tree Search?

If this were a **normal Binary Tree**, we wouldn't know where the value is.

We might need:

```text
search LEFT
+
search RIGHT
```

But BST gives us direction.

### Normal Binary Tree

```text
        6
       / \
      2   8

Search 8:
→ Could be left
→ Could be right
```

### BST

```text
        6
       / \
      2   8

Search 8:
8 > 6
   ↓
RIGHT
```

So BST makes searching much faster.

---

# Complexity

Let `H` = height of BST.

### Time

We follow only **one path**:

```text
O(H)
```

### Balanced BST

```text
H = log N
```

Therefore:

```text
O(log N)
```

### Skewed BST

Example:

```text
1
 \
  2
   \
    3
     \
      4
```

Here:

```text
H = N
```

Therefore:

```text
O(N)
```

### Space — Recursive

Because of recursion stack:

```text
O(H)
```

---

# Iterative Version ⭐

We can also avoid recursion:

```cpp
class Solution {
public:
    bool search(Node* root, int key) {

        while(root != NULL) {

            if(root->data == key)
                return true;

            if(key < root->data)
                root = root->left;
            else
                root = root->right;
        }

        return false;
    }
};
```

### Complexity

```text
Time  = O(H)
Space = O(1) ⭐
```

So the **iterative version is space-optimal**.

---

# Recursive vs Iterative

| Approach        |   Time | Extra Space |
| --------------- | -----: | ----------: |
| Recursive       | `O(H)` |      `O(H)` |
| **Iterative ⭐** | `O(H)` |    **O(1)** |

Your recursive solution is already **time-optimal**. The iterative version only improves extra space.
