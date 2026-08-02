# 📝 LeetCode 101 – Symmetric Tree

**Problem Link:**
[LeetCode 101 – Symmetric Tree](https://leetcode.com/problems/symmetric-tree/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given the **root** of a binary tree.

Return

```text
true
```

if the tree is **symmetric (mirror image of itself)**,

otherwise return

```text
false
```

---

# Example 1

```text
        1
      /   \
     2     2
    / \   / \
   3   4 4   3
```

Output

```text
true
```

Because the left subtree is the mirror image of the right subtree.

---

# Example 2

```text
        1
      /   \
     2     2
      \      \
       3      3
```

Output

```text
false
```

Because

```text
Left Tree

NULL 3
```

is **not** the mirror of

```text
Right Tree

3 NULL
```

---

# 💡 Key Observation

The question does **not** ask whether the left subtree is equal to the right subtree.

It asks whether the left subtree is the **mirror** of the right subtree.

---

# ❌ Normal Comparison

```text
Left.left   ↔ Right.left

Left.right  ↔ Right.right
```

Wrong.

---

#  Mirror Comparison

```text
Left.left   ↔ Right.right

Left.right  ↔ Right.left
```

Correct.

---

# 🧠 Intuition

Create a recursive function

```cpp
isMirror(left, right)
```

This function checks whether two trees are mirror images.

## Base Case 1

Both nodes are NULL.

```text
NULL

NULL
```

Mirror?

```text
Yes
```

Return

```cpp
true
```



## Base Case 2

One node is NULL.

```text
NULL

3
```

Mirror?

```text
No
```

Return

```cpp
false
```


## Base Case 3

Values are different.

```text
2

3
```

Return

```cpp
false
```

---

# Recursive Case

Current values are equal.

Now compare

```text
Left.left

   ↓

Right.right
```

AND

```text
Left.right

   ↓

Right.left
```

Both must be true.

---

# Recursive Formula

```cpp
return isMirror(left->left, right->right) &&
       isMirror(left->right, right->left);
```

---

# Visualization

```text
          Root
         /    \
      Left    Right
```

Compare

```text
Left.left

    ↓

Right.right
```

AND

```text
Left.right

    ↓

Right.left
```

---

# Algorithm

```text
Call

isMirror(root->left, root->right)

    ↓

Both NULL ?

    ↓

Return true

    ↓

One NULL ?

    ↓

Return false

    ↓

Values Different ?

    ↓

Return false

    ↓

Compare

LL ↔ RR

AND

LR ↔ RL

    ↓

Return Result
```

---

# Dry Run

Input

```text
        1
      /   \
     2     2
    / \   / \
   3   4 4   3
```

Call

```text
isMirror(2,2)
```

Values are same.

Now compare

```text
3 ↔ 3
```

Equal.

Compare children

```text
NULL ↔ NULL

true
```

Again

```text
NULL ↔ NULL

true
```

Return

```text
true
```

Now compare

```text
4 ↔ 4
```

Equal.

Compare children

```text
NULL ↔ NULL

true
```

Again

```text
NULL ↔ NULL

true
```

Return

```text
true
```

Both recursive calls returned

```text
true
```

Final Answer

```text
true
```

---

# Why Compare LL ↔ RR?

Suppose

```text
        1
      /   \
     2     2
    /         \
   3           3
```

Mirror

```text
3

↓

3
```

They are

```text
Left.left

↓

Right.right
```

Not

```text
Left.left

↓

Right.left
```

---

# Complexity

Every node is visited exactly once.

```text
Time : O(N)
```

Recursion stack

```text
Space : O(H)
```

where

```text
H = Height of Tree
```

Worst Case

```text
O(N)
```

Balanced Tree

```text
O(log N)
```
