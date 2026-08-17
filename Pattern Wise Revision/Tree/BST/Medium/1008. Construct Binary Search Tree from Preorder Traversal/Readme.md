# 📝 LeetCode 1008 — Construct Binary Search Tree from Preorder Traversal

### 🔗 LeetCode 1008

[LeetCode 1008 — Construct Binary Search Tree from Preorder Traversal](https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/?utm_source=chatgpt.com)

### 🔗 GFG — Preorder to BST

[GFG — Preorder to BST](https://www.geeksforgeeks.org/problems/preorder-to-postorder4423/1?utm_source=chatgpt.com)

> Both problems use the same core idea: **construct a BST from its preorder traversal**.

---

# Problem Statement

Given a **preorder traversal** of a Binary Search Tree, construct the original BST and return its root.

### Preorder traversal:

```text
Root → Left → Right
```

For example:

```text
preorder = [8, 5, 1, 7, 10, 12]
```

We need to construct:

```text
          8
        /   \
       5     10
      / \      \
     1   7      12
```

---

# Main Observation

Two properties are used:

### Property 1 — Preorder

```text
Root → Left → Right
```

Therefore:

> **The first element of preorder is always the root.**

For:

```text
[8, 5, 1, 7, 10, 12]
```

First element:

```text
8
```

So:

```text
8 = Root
```

### Property 2 — BST

For every node:

```text
Left < Root < Right
```

Therefore, after creating a root, we know the valid range for its children.

For root `8`:

```text
Left  → (-∞, 8)
Right → (8, +∞)
```

### Memory Trick

> **“Preorder gives ROOT, BST gives RANGE.”**

---

# Your Code

```cpp
class Solution {
public:

    TreeNode* BST(vector<int>& preorder,
                  int& index,
                  int lower,
                  int upper) {

        // Current element cannot belong to this subtree
        if(index == preorder.size() ||
           preorder[index] > upper ||
           preorder[index] < lower)
            return NULL;

        // Create root
        TreeNode* root = new TreeNode(preorder[index++]);

        // Build left subtree
        root->left = BST(preorder,
                         index,
                         lower,
                         root->val);

        // Build right subtree
        root->right = BST(preorder,
                          index,
                          root->val,
                          upper);

        return root;
    }

    TreeNode* bstFromPreorder(vector<int>& preorder) {

        int index = 0;

        return BST(preorder,
                   index,
                   INT_MIN,
                   INT_MAX);
    }
};
```

---

# What Is `index`?

```cpp
int index = 0;
```

`index` tells us:

> **Which preorder element we are currently processing.**

Example:

```text
preorder:

Index:   0  1  2  3  4  5
Value:   8  5  1  7 10 12
```

Initially:

```text
index = 0
```

So:

```text
preorder[index] = 8
```

After creating `8`:

```cpp
index++;
```

Now:

```text
index = 1
```

Next element:

```text
preorder[1] = 5
```

---

# Why `index` Is Passed by Reference?

Your function:

```cpp
TreeNode* BST(..., int& index, ...)
```

uses:

```cpp
int& index
```

because all recursive calls must use the **same index**.

We want:

```text
8
 ↓
index = 1

5
 ↓
index = 2

1
 ↓
index = 3

7
 ↓
index = 4
```

If `index` were passed by value, every recursive call would get its own copy.

### Remember

> `int& index` = **one shared pointer into the preorder array.**

---

# Understanding `lower` and `upper`

These two variables define:

> **The valid range in which the current node is allowed to exist.**

Initially:

```cpp
lower = INT_MIN
upper = INT_MAX
```

So root can be anything in:

```text
(-∞, +∞)
```

---

# Root Creation

This line:

```cpp
TreeNode* root = new TreeNode(preorder[index++]);
```

does two things:

### 1. Create node

```cpp
preorder[index]
```

becomes the current root.

### 2. Increment index

```cpp
index++
```

moves to the next preorder element.

Example:

```text
index = 0

preorder[index] = 8
```

Create:

```text
root = 8
```

Then:

```text
index = 1
```

---

# Building the Left Subtree

```cpp
root->left = BST(preorder,
                 index,
                 lower,
                 root->val);
```

Suppose:

```text
root = 8
```

Then left subtree range is:

```text
lower → 8
```

So:

```text
Left range:

(-∞, 8)
```

Why?

Because BST requires:

```text
Left < Root
```

---

# Building the Right Subtree

```cpp
root->right = BST(preorder,
                  index,
                  root->val,
                  upper);
```

For root `8`:

```text
Right range:

(8, +∞)
```

Because:

```text
Right > Root
```

---

# Most Important Condition 

```cpp
if(index == preorder.size() ||
   preorder[index] > upper ||
   preorder[index] < lower)
    return NULL;
```

This condition decides:

> **Can the current preorder element belong to this subtree?**

There are three cases.


## Case 1 — No elements left

```cpp
index == preorder.size()
```

Preorder is finished.

So:

```cpp
return NULL;
```


## Case 2 — Current value is too large

```cpp
preorder[index] > upper
```

The value cannot belong to this subtree.

Return:

```cpp
NULL
```

## Case 3 — Current value is too small

```cpp
preorder[index] < lower
```

Again, it doesn't belong to this subtree.

Return:

```cpp
NULL
```

---

# Why Don't We Increment `index` When Range Is Invalid?

Very important.

Suppose:

```text
Current value = 10
```

but current subtree allows:

```text
1 < value < 8
```

Then:

```text
10 > 8
```

So `10` **doesn't belong to this subtree**.

We simply:

```cpp
return NULL;
```

We do **not** do:

```cpp
index++;
```

because `10` may belong to the **parent's right subtree**.

---

# Complete Dry Run 

Consider:

```text
preorder = [8, 5, 1, 7, 10, 12]
```

Expected BST:

```text
          8
        /   \
       5     10
      / \      \
     1   7      12
```

Initial:

```text
index = 0
range = (-∞, +∞)
```


## Create `8`

```text
preorder[index] = 8
```

8 belongs to:

```text
(-∞, +∞)
```

Create:

```text
        8
```

Then:

```text
index = 1
```


## Build Left of 8

Range:

```text
(-∞, 8)
```

Current:

```text
preorder[1] = 5
```

Check:

```text
-∞ < 5 < 8
```

✅ Valid.

Create:

```text
        8
       /
      5
```

Then:

```text
index = 2
```


## Build Left of 5

Range:

```text
(-∞, 5)
```

Current:

```text
preorder[2] = 1
```

Check:

```text
-∞ < 1 < 5
```

✅

Create:

```text
        8
       /
      5
     /
    1
```

Then:

```text
index = 3
```


## Build Left of 1

Range:

```text
(-∞, 1)
```

Current:

```text
preorder[3] = 7
```

Check:

```text
7 > 1
```

❌ Doesn't belong to left subtree of `1`.

So:

```cpp
return NULL;
```

Important:

```text
index remains 3
```

because `7` may belong somewhere else.

## Build Right of 1

Range:

```text
(1, 5)
```

Current:

```text
preorder[3] = 7
```

Check:

```text
7 > 5
```

❌

So:

```text
return NULL
```

`7` doesn't belong to the subtree of `5`.

It will be considered later for the appropriate ancestor.


## Build Right of 5

Range:

```text
(5, 8)
```

Current:

```text
preorder[3] = 7
```

Check:

```text
5 < 7 < 8
```

✅

Create:

```text
        8
       /
      5
     / \
    1   7
```

Then:

```text
index = 4
```

## Build Right of 8

Range:

```text
(8, +∞)
```

Current:

```text
preorder[4] = 10
```

Check:

```text
10 > 8
```

✅

Create:

```text
          8
        /   \
       5     10
      / \
     1   7
```

Then:

```text
index = 5
```


## Build Left of 10

Range:

```text
(8, 10)
```

Current:

```text
preorder[5] = 12
```

Check:

```text
12 > 10
```

❌

So:

```text
left of 10 = NULL
```

`index` remains `5`.

## Build Right of 10

Range:

```text
(10, +∞)
```

Current:

```text
preorder[5] = 12
```

Check:

```text
10 < 12
```

✅

Create:

```text
          8
        /   \
       5     10
      / \      \
     1   7      12
```

Then:

```text
index = 6
```

Preorder finished.

---

# Dry Run

Input:

```text
[8, 5, 1, 7, 10, 12]
```

Processing:

```text
8 → root
5 → left of 8
1 → left of 5
7 → right of 5
10 → right of 8
12 → right of 10
```

Final tree:

```text
          8
        /   \
       5     10
      / \      \
     1   7      12
```

---

# Dry Run Table

| `index` | Value | Range      | Action      |
| ------: | ----: | ---------- | ----------- |
|       0 |     8 | `(-∞, +∞)` | Root        |
|       1 |     5 | `(-∞, 8)`  | Left of 8   |
|       2 |     1 | `(-∞, 5)`  | Left of 5   |
|       3 |     7 | `(-∞, 1)`  | ❌ NULL      |
|       3 |     7 | `(1, 5)`   | ❌ NULL      |
|       3 |     7 | `(5, 8)`   | Right of 5  |
|       4 |    10 | `(8, +∞)`  | Right of 8  |
|       5 |    12 | `(8, 10)`  | ❌ NULL      |
|       5 |    12 | `(10, +∞)` | Right of 10 |

---

# Why This Approach Is Efficient

A common approach is:

```text
Preorder
 ↓
Sort / find ranges
 ↓
Construct tree
```

But our approach uses the BST property directly.

We process every preorder element once.

### Time

```text
O(N)
```

### Space

Recursion stack:

```text
O(H)
```

where `H` is the height of the constructed BST.

So:

```text
Time  = O(N)
Space = O(H)
```

---

# Important Difference: Preorder vs Inorder

For BST problems:

### Inorder

```text
Left → Root → Right
```

gives:

```text
Sorted Order
```

### Preorder

```text
Root → Left → Right
```

gives:

```text
Root first
```

That's why this problem uses:

```text
Preorder → Root
BST → Range
```

### Key Trick

> **Preorder tells us WHAT is the root; bounds tell us WHERE it belongs.**

---

# Why `lower` and `upper` Change

Suppose:

```text
root = 8
```

Initially:

```text
(-∞, +∞)
```

### Left of 8

```text
(-∞, 8)
```

because:

```text
value < 8
```

### Right of 8

```text
(8, +∞)
```

because:

```text
value > 8
```

Now suppose left child is `5`.

Its left:

```text
(-∞, 5)
```

Its right:

```text
(5, 8)
```

Notice the upper bound `8` is still preserved.

That's what makes the range approach powerful.

---

# Example Showing Why Full Range Is Necessary

Consider:

```text
        8
       /
      5
       \
        7
```

`7` is valid because:

```text
5 < 7 < 8
```

When checking right subtree of `5`, its range is:

```text
(5, 8)
```

Not:

```text
(5, +∞)
```

because `7` is still inside the left subtree of `8`.

This is why we carry **both `lower` and `upper` bounds**.

---

# Solution — Is It Optimized?

Yes. ✅

Your approach:

```text
Preorder + Index + Bounds
```

is the standard **O(N)** solution.

```text
Time  = O(N)
Space = O(H)
```

You are not using:

* sorting
* inorder vector
* extra tree traversal

So this is an excellent solution for placement/interview preparation.

---

## Time Complexity: `O(N)`

Each element of `preorder` is processed **once**.

```text
N nodes
↓
Each node created/check once
↓
O(N)
```

## Space Complexity: `O(H)`

Only the **recursion stack** uses extra space.

* Balanced BST → `H = log N` → **O(log N)**
* Skewed BST → `H = N` → **O(N)**

So:

```text
Time  = O(N)
Space = O(H)
`