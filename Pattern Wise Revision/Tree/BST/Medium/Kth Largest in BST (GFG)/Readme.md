# 📝 Kth Largest in BST — GFG

### 🔗 GFG — Kth Largest Element in BST

[GFG — Kth Largest Element in BST](https://www.geeksforgeeks.org/problems/kth-largest-element-in-bst/1?utm_source=chatgpt.com)

---

# Problem Statement

Given the root of a **Binary Search Tree (BST)** and an integer `k`, find the **kth largest element** in the BST.

### Example

```text
        5
       / \
      3   7
     / \ / \
    2  4 6  8
```

Sorted order:

```text
2  3  4  5  6  7  8
```

Largest elements:

```text
1st largest = 8
2nd largest = 7
3rd largest = 6
4th largest = 5
```

If:

```text
k = 3
```

Answer:

```text
6
```

---

# Main Observation

We know:

### BST Inorder

```text
Left → Root → Right
```

gives:

```text
Ascending order
```

Example:

```text
2 → 3 → 4 → 5 → 6 → 7 → 8
```

But we need **largest** elements.

So simply reverse the inorder traversal:

```text
Right → Root → Left
```

This gives:

```text
8 → 7 → 6 → 5 → 4 → 3 → 2
```

This is called:

> **Reverse Inorder Traversal**


### Memory Trick

> **Smallest → go LEFT first**
> **Largest → go RIGHT first**

---

# Your Code

```cpp
class Solution {
public:

    void klargest(Node* root, int &ans, int &k) {

        if(!root)
            return;

        // Right
        klargest(root->right, ans, k);

        // Current
        k--;

        if(k == 0) {
            ans = root->data;
            return;
        }

        if(k < 0)
            return;

        // Left
        klargest(root->left, ans, k);
    }

    int kthLargest(Node *root, int k) {

        int ans;

        klargest(root, ans, k);

        return ans;
    }
};
```

---

# Why Right First?

This is the most important difference from **Kth Smallest**.

For BST:

```text
        5
       / \
      3   7
```

Right side contains larger values.

So for kth largest:

```cpp
klargest(root->right, ans, k);
```

We go to the **right first**.

Traversal becomes:

```text
RIGHT → ROOT → LEFT
```

---

# Reverse Inorder

Normal inorder:

```text
LEFT → ROOT → RIGHT
```

gives:

```text
2 → 3 → 4 → 5 → 6 → 7 → 8
```

Reverse inorder:

```text
RIGHT → ROOT → LEFT
```

gives:

```text
8 → 7 → 6 → 5 → 4 → 3 → 2
```

Therefore:

```text
1st visited = largest
2nd visited = 2nd largest
3rd visited = 3rd largest
```

---

# Why `k--`?

Every visited node represents the next largest element.

Suppose:

```text
k = 3
```

Reverse inorder:

```text
8 → 7 → 6
```

### Visit 8

```text
k = 3
k-- → 2
```

### Visit 7

```text
k = 2
k-- → 1
```

### Visit 6

```text
k = 1
k-- → 0
```

Now we found the 3rd largest element.

---

# When `k == 0`

```cpp
if(k == 0) {
    ans = root->data;
    return;
}
```

Once:

```text
k == 0
```

the current node is the kth largest.

So:

```cpp
ans = root->data;
```

stores the answer.

---

# Why `if(k < 0)`?

Your code has:

```cpp
if(k < 0)
    return;
```

This is used to stop unnecessary traversal if `k` has already gone below zero.

However, there's an important point:

> A cleaner implementation is to stop the recursion immediately when the answer is found, rather than relying on `k < 0`.

We'll see that below.

---

# Complete Dry Run 

Consider:

```text
        5
       / \
      3   7
     / \ / \
    2  4 6  8
```

Suppose:

```text
k = 3
```

### Reverse inorder:

```text
8 → 7 → 6 → 5 → 4 → 3 → 2
```

Initial:

```text
k = 3
ans = ?
```


### Node 8

```text
k = 3
```

Decrease:

```text
k = 2
```

Not zero.

Continue.


### Node 7

```text
k = 2
```

Decrease:

```text
k = 1
```

Not zero.

Continue.


### Node 6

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
```

is true.

So:

```text
ans = 6
```

Return.

### Final Answer

```text
6
```

---

#  Dry Run Table

| Reverse Inorder Node | `k` Before | `k--` | Answer |
| -------------------: | ---------: | ----: | -----: |
|                    8 |          3 |     2 |      — |
|                    7 |          2 |     1 |      — |
|                    6 |          1 |     0 |  **6** |

So:

```text
Kth Largest = 6
```

---

# Another Example

Tree:

```text
        4
       / \
      2   6
     / \ / \
    1  3 5  7
```

Reverse inorder:

```text
7 → 6 → 5 → 4 → 3 → 2 → 1
```

For:

```text
k = 4
```

Count:

```text
1st → 7
2nd → 6
3rd → 5
4th → 4
```

Answer:

```text
4
```

---

# Kth Smallest vs Kth Largest

This is extremely important for BST questions.

| Problem      | Traversal             |
| ------------ | --------------------- |
| Kth Smallest | `Left → Root → Right` |
| Kth Largest  | `Right → Root → Left` |

### Kth Smallest

```text
2 → 3 → 4 → 5 → 6 → 7 → 8
 ↑
smallest first
```

### Kth Largest

```text
8 → 7 → 6 → 5 → 4 → 3 → 2
 ↑
largest first
```

### Trick

> **Small → Left**
> **Large → Right**

---

# Why `k` Is Passed by Reference?

Your function:

```cpp
void klargest(Node* root, int &ans, int &k)
```

uses:

```cpp
int &k
```

because the same `k` must be updated throughout recursion.

Example:

```text
k = 3
 ↓
visit 8 → k = 2
 ↓
visit 7 → k = 1
 ↓
visit 6 → k = 0
```

All recursive calls need to see the updated `k`.

Therefore:

```cpp
int &k
```

means:

> **All recursive calls share the same `k`.**

---

# Why `ans` Is Passed by Reference?

```cpp
int &ans
```

When kth largest is found:

```cpp
ans = root->data;
```

we need to update the original `ans` from `kthLargest()`.

So:

```cpp
int &ans
```

allows the recursive function to modify the original variable.

---

# One Improvement to Your Code 

Your code is correct, but this:

```cpp
if(k < 0)
    return;
```

isn't the cleanest way to stop.

A better version uses a `bool` to propagate that the answer has already been found:

```cpp
class Solution {
public:

    bool klargest(Node* root, int &ans, int &k) {

        if(!root)
            return false;

        // Right
        if(klargest(root->right, ans, k))
            return true;

        // Current
        k--;

        if(k == 0) {
            ans = root->data;
            return true;
        }

        // Left
        return klargest(root->left, ans, k);
    }

    int kthLargest(Node* root, int k) {

        int ans = 0;

        klargest(root, ans, k);

        return ans;
    }
};
```

### Why is this cleaner?

When kth largest is found:

```text
6 found
 ↓
return true
 ↓
parent gets true
 ↓
returns true
 ↓
entire traversal stops
```

So we don't visit unnecessary nodes.

---

# Complexity

Let:

* `N` = number of nodes
* `H` = height of BST

### Time

Worst case:

```text
O(N)
```

We may have to visit all nodes.

With early stopping, only nodes until the kth largest are processed, but worst-case remains `O(N)`.

### Space

Recursion stack:

```text
O(H)
```

Balanced BST:

```text
O(log N)
```

Skewed BST:

```text
O(N)
```

### Final

```text
Time  = O(N)
Space = O(H)
```
