# 📝 LeetCode 938 — Range Sum of BST

[LeetCode 938 – Range Sum of BST](https://leetcode.com/problems/range-sum-of-bst/?utm_source=chatgpt.com)

# Problem Statement

Given the root of a **Binary Search Tree (BST)** and two integers `low` and `high`, return the **sum of all node values** that lie in the inclusive range:

```text
low <= node->val <= high
```

### Example

```text
        10
       /  \
      5    15
     / \     \
    3   7     18
```

Given:

```text
low = 7
high = 15
```

Valid nodes:

```text
7, 10, 15
```

Answer:

```text
7 + 10 + 15 = 32
```

---

# Approach 1 — Inorder + Vector

## Idea

Since this is a BST:

```text
Inorder = Sorted Order
```

Example:

```text
        10
       /  \
      5    15
     / \     \
    3   7     18
```

Inorder:

```text
3 → 5 → 7 → 10 → 15 → 18
```

Now simply check every value:

```text
low <= value <= high
```

and add it to `sum`.

---

### Approach 2 — BST Pruning ⭐ Optimized

```text
BST
 ↓
Use BST Property
 ↓
Eliminate unnecessary subtrees
 ↓
Sum only useful nodes
```

---

# Approach 1 — Dry Run

Tree:

```text
        10
       /  \
      5    15
     / \     \
    3   7     18
```

Range:

```text
low = 7
high = 15
```

### Step 1 — Inorder

```text
3 → 5 → 7 → 10 → 15 → 18
```

### Step 2 — Check Range

| Value | In Range? | Sum |
| ----: | :-------: | --: |
|     3 |     ❌     |   0 |
|     5 |     ❌     |   0 |
|     7 |     ✅     |   7 |
|    10 |     ✅     |  17 |
|    15 |     ✅     |  32 |
|    18 |     ❌     |  32 |

### Answer

```text
32
```

---

# Complexity of Approach 1

### Time

Inorder visits all `N` nodes:

```text
O(N)
```

Then we scan the vector:

```text
O(N)
```

Overall:

```text
O(N)
```

### Extra Space

Vector stores all nodes:

```text
O(N)
```

plus recursion stack:

```text
O(H)
```

So auxiliary space is:

```text
O(N)
```

---

# 6. Approach 2 — Optimized BST Pruning ⭐

We can do better conceptually by **not visiting unnecessary subtrees**.

BST property:

```text
             root
            /    \
       smaller   greater
```

For a range:

```text
[low, high]
```

we have 3 cases.

## Case 1 — `root->val < low`

Example:

```text
low = 7

        5
       / \
      3   7
```

`5` is smaller than `7`.

Everything on the **left** of `5` is even smaller:

```text
3 < 5 < 7
```

Therefore, the entire left subtree can be ignored.

```text
        5
       / \
    IGNORE  7
```

Go right:

```cpp
return rangeSumBST(root->right, low, high);
```



## Case 2 — `root->val > high`

Example:

```text
high = 15

        18
       /  \
     15    20
```

`18` is greater than `15`.

Everything on the **right** is even greater.

So ignore the right subtree.

```text
        18
       /  \
   search  IGNORE
```

Go left:

```cpp
return rangeSumBST(root->left, low, high);
```


##  Case 3 — Root Is Inside Range

If:

```text
low <= root->val <= high
```

then the current node is valid.

Add it:

```cpp
root->val
```

But both left and right subtrees can contain valid values.

So:

```cpp
return root->val
     + rangeSumBST(root->left, low, high)
     + rangeSumBST(root->right, low, high);
```


---

# Optimized Solution — Dry Run

Tree:

```text
        10
       /  \
      5    15
     / \     \
    3   7     18
```

Range:

```text
low = 7
high = 15
```

## Step 1 — Root = 10

Check:

```text
7 <= 10 <= 15
```

So `10` is valid.

```text
sum = 10
```

Search both sides.

```text
             10
            /  \
         search search
```

## Step 2 — Node = 5

Check:

```text
5 < 7
```

So `5` is too small.

Everything on its left is even smaller:

```text
        5
       / \
      3   7
      ↑
   IGNORE
```

We **don't visit 3**.

Go directly right:

```text
5 → 7
```

## Step 3 — Node = 7

Check:

```text
7 <= 7 <= 15
```

Valid.

```text
sum = 10 + 7
    = 17
```


## Step 4 — Node = 15

Check:

```text
7 <= 15 <= 15
```

Valid.

```text
sum = 17 + 15
    = 32
```

Search its right subtree.

## Step 5 — Node = 18

Check:

```text
18 > 15
```

So `18` is too large.

Everything on its right is even larger.

Therefore:

```text
18
 \
  IGNORE
```

Go left.

Here left is `NULL`.

Return.


## Final Answer

```text
7 + 10 + 15 = 32
```

---

#  Most Important Optimization

Compare the two approaches:

### Approach 1

```text
        10
       /  \
      5    15
     / \     \
    3   7     18
```

Inorder visits:

```text
3 → 5 → 7 → 10 → 15 → 18
```

**All nodes are visited.**

### Approach 2

We can skip:

```text
3
```

because:

```text
3 < 5 < low
```

And skip unnecessary nodes/subtrees whenever BST tells us they cannot contain a valid value.

So:

```text
BST Property → Pruning
```

is the optimization.

---

# 12. Comparison of Both Solutions

| Feature            | Inorder + Vector | BST Pruning     |
| ------------------ | ---------------- | --------------- |
| Pattern            | Inorder          | BST Property    |
| Uses Vector        | ✅                | ❌               |
| Visits all nodes   | Yes              | Not necessarily |
| Time               | O(N)             | O(N) worst case |
| Space              | O(N)             | O(H)            |
| Easy to understand | ⭐⭐⭐⭐⭐            | ⭐⭐⭐⭐            |
| Uses BST advantage | ❌                | ✅               |
| Recommended        | Basic approach   | ⭐ Optimized     |
