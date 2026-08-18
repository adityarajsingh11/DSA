# 📝 GFG - BST with Dead End

### 🔗 GFG — BST with Dead End

[GFG — BST with Dead End](https://www.geeksforgeeks.org/problems/check-whether-bst-contains-dead-end/1?utm_source=chatgpt.com)

---

# Problem Statement

Given a **BST**, check whether the tree contains a **dead end** or not.

### What is a Dead End?

A **dead end** is a leaf node where **no new value can be inserted** while maintaining the BST property.

For a leaf node `x`, suppose its valid range is:

```text
(lower, upper)
```

Then possible integer values around `x` are:

```text
x - 1
x
x + 1
```

If:

```text
x - lower == 1
```

and

```text
upper - x == 1
```

then:

```text
lower = x - 1
upper = x + 1
```

So there is **no integer value available** to insert.

Therefore, `x` is a **dead end**.

---

# Main Idea — Range

Har node ka ek **valid range** hota hai.

Example:

```text
                         8
                  (0, INT_MAX)
                    /       \
                   /         \
                  5           10
               (0,8)       (8,INT_MAX)
                /  \
               /    \
              2      7
            (0,5)  (5,8)
             /
            1
          (0,2)
```

Here:

```text
Node 8 → (0, INT_MAX)
```

because initially BST values are greater than `0`.

For node `5`:

```text
(0, 8)
```

because:

```text
5 < 8
```

For node `2`:

```text
(0, 5)
```

because:

```text
2 < 5
```

For node `1`:

```text
(0, 2)
```

---

# Why Range Is Important?

Suppose:

```text
       2
      /
     1
```

For node `1`:

```text
lower = 0
upper = 2
```

So:

```text
1 - 0 = 1
2 - 1 = 1
```

There is no integer available between the boundaries.

```text
0  1  2
   ↑
  leaf
```

Therefore:

> **1 is a dead end.**

---

# Code

```cpp
class Solution {
public:

    bool Dead(Node* root, int lower, int upper) {

        // No node
        if(!root)
            return 0;

        // Leaf node
        if(!root->left && !root->right) {

            if(root->data - lower == 1 &&
               upper - root->data == 1) {

                return 1;   // Dead end found
            }

            else
                return 0;
        }

        // Check left and right subtree
        return Dead(root->left, lower, root->data) ||
               Dead(root->right, root->data, upper);
    }

    bool isDeadEnd(Node* root) {

        return Dead(root, 0, INT_MAX);
    }
};
```

---

# Step-by-Step Code Explanation

## Step 1 — Base Case

```cpp
if(!root)
    return 0;
```

If there is no node:

```text
NULL → No dead end
```

So return:

```text
false
```

---

# Check Only Leaf Nodes

```cpp
if(!root->left && !root->right)
```

A dead end is checked only at a **leaf node**.

Why?

Because if a node already has a child, there is already a valid position available in that subtree.

So:

```text
Leaf → Check dead end
Non-leaf → Continue traversal
```

---

# Dead End Condition ⭐

```cpp
if(root->data - lower == 1 &&
   upper - root->data == 1)
```

Let's understand this separately.

Suppose:

```text
root->data = 1
lower = 0
upper = 2
```

Then:

```text
1 - 0 = 1
2 - 1 = 1
```

Both conditions are true.

Therefore:

```text
1 = Dead End
```

---

# Visual Understanding

For:

```text
Node = 1
Range = (0, 2)
```

Possible integer values:

```text
0   1   2
    ↑
   Node
```

`0` is already the lower boundary.

`2` is already the upper boundary.

So there is **no free integer position** around `1`.

Hence:

```text
1 → Dead End
```

---

# Why Start With `lower = 0`?

Your code:

```cpp
return Dead(root, 0, INT_MAX);
```

GFG's BST dead-end definition works with positive BST values, so the smallest allowed value is considered `1`.

Therefore:

```text
lower = 0
```

represents the boundary just below the smallest valid value.

Example:

```text
       2
      /
     1
```

Node `1` gets:

```text
(0,2)
```

and becomes a dead end.

---

# How Ranges Are Passed

This is the most important part.

For current node:

```text
root = 8
```

its range:

```text
(0, INT_MAX)
```

### Left subtree

Everything must be:

```text
< 8
```

So:

```cpp
Dead(root->left, lower, root->data)
```

becomes:

```text
(0, 8)
```

### Right subtree

Everything must be:

```text
> 8
```

So:

```cpp
Dead(root->right, root->data, upper)
```

becomes:

```text
(8, INT_MAX)
```

---

# Complete Range Diagram ⭐

Consider:

```text
                         8
                  (0, INT_MAX)
                    /       \
                   /         \
                  5           10
               (0,8)       (8,INT_MAX)
                /  \
               /    \
              2      7
            (0,5)  (5,8)
             /
            1
          (0,2)
```

Now look at node `1`:

```text
lower = 0
upper = 2
```

Check:

```text
1 - 0 = 1
2 - 1 = 1
```

Therefore:

```text
          1
        (0,2)
          ↓
       DEAD END
```

---

# ⭐ Proper Dry Run

Take:

```text
                         8
                       /   \
                      5     10
                     / \
                    2   7
                   /
                  1
```

Start:

```text
Dead(root, 0, INT_MAX)
```


## Step 1 — Node 8

Range:

```text
(0, INT_MAX)
```

`8` is not a leaf.

So check:

```text
Left:
Dead(5, 0, 8)

Right:
Dead(10, 8, INT_MAX)
```


## Step 2 — Node 5

Range:

```text
(0, 8)
```

Not a leaf.

Check:

```text
Left:
Dead(2, 0, 5)

Right:
Dead(7, 5, 8)
```


## Step 3 — Node 2

Range:

```text
(0, 5)
```

Not a leaf because it has left child `1`.

So:

```text
Left:
Dead(1, 0, 2)
```


## Step 4 — Node 1 ⭐

Range:

```text
(0, 2)
```

Node `1` is a leaf.

Check:

```text
root->data - lower
= 1 - 0
= 1
```

and:

```text
upper - root->data
= 2 - 1
= 1
```

Both true.

Therefore:

```text
return true;
```

The tree contains a dead end.

---

# What Happens to `||`?

Your code:

```cpp
return Dead(root->left, lower, root->data) ||
       Dead(root->right, root->data, upper);
```

`||` means:

```text
Left subtree has dead end
          OR
Right subtree has dead end
```

If either side returns `true`:

```text
true || anything = true
```

So we don't need to search further.

### Example

If:

```text
Left → true
```

then:

```text
true || Right
```

is already:

```text
true
```

C++ **short-circuits**, so the right side may not even be evaluated.

---

# Example With NO Dead End

Consider:

```text
        8
       / \
      5   10
     / \
    3   7
```

Check leaf `3`.

Its range:

```text
(0, 5)
```

Check:

```text
3 - 0 = 3 ❌
5 - 3 = 2 ❌
```

Not dead.

Leaf `7`:

```text
(5, 8)
```

Check:

```text
7 - 5 = 2 ❌
8 - 7 = 1
```

Not dead.

Leaf `10`:

```text
(8, INT_MAX)
```

Not dead.

Therefore:

```text
Answer = false
```

---

# Another Dead-End Example

Consider:

```text
        8
       /
      4
     /
    2
   /
  1
```

Ranges:

```text
8 → (0,∞)
4 → (0,8)
2 → (0,4)
1 → (0,2)
```

At `1`:

```text
1 - 0 = 1
2 - 1 = 1
```

Therefore:

```text
1 = Dead End
```

---

# Why Only Leaf Nodes?

Suppose:

```text
        5
       /
      3
       \
        4
```

Node `3` is not a leaf.

Even if its range looks restricted, it already has a child.

The algorithm only needs to check whether a **leaf has no possible insertion position**.

Hence:

```cpp
if(!root->left && !root->right)
```

---

# 18. Important Formula ⭐

For a leaf `x` with range:

```text
(lower, upper)
```

Dead end exists when:

```text
x - lower == 1
```

AND

```text
upper - x == 1
```

Equivalent:

```text
lower = x - 1
upper = x + 1
```

### Easy Trick

> **Leaf ke dono side koi integer ki jagah nahi bachi → Dead End.**

---

# Complexity

Let `N` = number of nodes.

Every node can be visited once.

### Time

```text
O(N)
```

### Space

Recursion stack:

```text
O(H)
```

where `H` = height of BST.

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
