# 📝 LeetCode 530 — Minimum Absolute Difference in BST

[LeetCode 530 – Minimum Absolute Difference in BST](https://leetcode.com/problems/minimum-absolute-difference-in-bst/?utm_source=chatgpt.com)

# Problem Statement

Given the root of a **Binary Search Tree (BST)**, find the **minimum absolute difference between the values of any two different nodes**.

### Example

```text
        4
       / \
      2   6
     / \
    1   3
```

Inorder traversal:

```text
1 → 2 → 3 → 4 → 6
```

Differences:

```text
2 - 1 = 1
3 - 2 = 1
4 - 3 = 1
6 - 4 = 2
```

Therefore:

```text
Answer = 1
```

---

## Why Inorder?

A BST's inorder traversal always gives values in **ascending order**.

Example:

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

Since the values are sorted, the minimum difference will always occur between **two adjacent values**.

---

# Important Observation

Suppose sorted values are:

```text
1  2  3  4  6
```

We only need to check:

```text
2 - 1
3 - 2
4 - 3
6 - 4
```

We don't need:

```text
3 - 1
4 - 1
6 - 1
...
```

because those differences will always be greater than or equal to an adjacent difference.

So while doing inorder traversal, we only need:

```text
Current node
     ↕
Previous node
```

---

# Variables

We need two variables:

```cpp
int ans = INT_MAX;
TreeNode* prev = NULL;
```

### `ans`

Stores the minimum difference found so far.

Initially:

```text
ans = INT_MAX
```

because we haven't calculated any difference yet.

### `prev`

Stores the **previous node visited during inorder traversal**.

---

# 5. Why `prev` Is Important

Suppose inorder traversal is:

```text
1 → 2 → 3 → 4 → 6
```

When we are at `2`:

```text
prev = 1
current = 2
```

Calculate:

```text
2 - 1 = 1
```

Then:

```text
prev = 2
```

Next:

```text
prev = 2
current = 3
```

Calculate:

```text
3 - 2 = 1
```

So:

```text
Current - Previous
```

is the main calculation.

---

#  Why `TreeNode*& prev`?

We don't want `prev` to be copied in every recursive call.

We want the **original `prev` from `getMinimumDifference()` to change**.

```cpp
TreeNode*& prev
```

means:

> Pass the pointer `prev` by reference.

Therefore:

```cpp
prev = root;
```

inside recursion changes the same `prev` that exists in the main function.

### Flow

```text
getMinimumDifference()

prev = NULL
    ↓
visit 1
    ↓
prev = 1
    ↓
visit 2
    ↓
prev = 2
    ↓
visit 3
    ↓
prev = 3
```

This is necessary because the next recursive call needs to know the previously visited node.

---

#  Why `int& ans`?

Same reason.

We want changes to `ans` inside recursion to remain available outside.

```cpp
ans = min(ans, difference);
```

So:

```cpp
int& ans
```

passes `ans` by reference.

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

Inorder:

```text
1 → 2 → 3 → 4 → 6
```

Initially:

```text
prev = NULL
ans = INT_MAX
```

## 🔵 Node 1

First node in inorder.

```text
current = 1
prev = NULL
```

Condition:

```cpp
prev != NULL
```

is false.

So no comparison.

Then:

```cpp
prev = root;
```

Now:

```text
prev = 1
ans = INT_MAX
```

## 🔵 Node 2

Now:

```text
current = 2
prev = 1
```

Difference:

```text
2 - 1 = 1
```

Update:

```text
ans = min(INT_MAX, 1)
    = 1
```

Then:

```cpp
prev = root;
```

Now:

```text
prev = 2
ans = 1
```

## 🔵 Node 3

```text
current = 3
prev = 2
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

## 🔵 Node 4

```text
current = 4
prev = 3
```

Difference:

```text
4 - 3 = 1
```

So:

```text
ans = 1
prev = 4
```

## 🔵 Node 6

```text
current = 6
prev = 4
```

Difference:

```text
6 - 4 = 2
```

Update:

```text
ans = min(1, 2)
    = 1
```

Then:

```text
prev = 6
```


## Final Answer

```text
ans = 1
```

---

# 12. Dry Run Table

| Current | Previous | Difference | `ans` |
| ------: | -------: | ---------: | ----: |
|       1 |     NULL |          — |     ∞ |
|       2 |        1 |          1 |     1 |
|       3 |        2 |          1 |     1 |
|       4 |        3 |          1 |     1 |
|       6 |        4 |          2 |     1 |

Final:

```text
Answer = 1
```

---

# Recursion Flow

For:

```text
        4
       / \
      2   6
     / \
    1   3
```

The recursion processes nodes in this order:

```text
4
↓
2
↓
1
↓
NULL
↑
1
↓
NULL
↑
2
↓
3
↓
NULL
↑
3
↓
NULL
↑
4
↓
6
```

The **processing order** is:

```text
1 → 2 → 3 → 4 → 6
```

which is inorder.

---

# Complexity

### Time

Every node is visited once:

```text
O(N)
```

### Auxiliary Space

Recursion stack:

```text
O(H)
```

where `H` is the height of the tree.

Balanced tree:

```text
O(log N)
```

Skewed tree:

```text
O(N)
```
