# 📝 LeetCode 235 — Lowest Common Ancestor of a Binary Search Tree

### 🔗 LeetCode 235

[LeetCode 235 — Lowest Common Ancestor of a Binary Search Tree](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/?utm_source=chatgpt.com)


[GFG — Lowest Common Ancestor in a BST](https://www.geeksforgeeks.org/problems/lowest-common-ancestor-in-a-bst/1?itm_source=geeksforgeeks&itm_medium=article&itm_campaign=bottom_sticky_on_article)

---

# Problem Statement

Given a **Binary Search Tree (BST)** and two nodes `p` and `q`, find their **Lowest Common Ancestor (LCA)**.

### What is LCA?

The **Lowest Common Ancestor** is the **lowest/deepest node** that has both `p` and `q` somewhere in its subtree.

Example:

```text
          6
        /   \
       2     8
      / \   / \
     0   4 7   9
        / \
       3   5
```

For:

```text
p = 2
q = 8
```

LCA:

```text
6
```

Because `6` is the first node where `2` and `8` go into different directions.

---

# Main BST Observation

BST property:

```text
Left  < Root < Right
```

Therefore, we don't need to search the entire tree.

At every node, compare `root->val` with `p` and `q`.

There are only **3 cases**.

---

# Three Cases

## Case 1 — Both p and q are smaller

```text
p < root
q < root
```

Then both nodes must be in the **left subtree**.

```text
        root
        /
       ?
```

So:

```cpp
return lowestCommonAncestor(root->left, p, q);
```

### Your code

```cpp
if(root->val > p->val && root->val > q->val)
```

## Case 2 — Both p and q are greater

```text
p > root
q > root
```

Then both must be in the **right subtree**.

```text
        root
           \
            ?
```

So:

```cpp
return lowestCommonAncestor(root->right, p, q);
```

### Your code

```cpp
else if(root->val < p->val && root->val < q->val)
```

## Case 3 — They Are on Different Sides

Suppose:

```text
p < root < q
```

Then:

```text
        root
        /  \
       p    q
```

So `root` is the LCA.

This also covers:

* `root == p`
* `root == q`

Therefore:

```cpp
else
    return root;
```

---

# Code

```cpp
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root,
                                   TreeNode* p,
                                   TreeNode* q) {

        if(root == NULL)
            return NULL;

        // Both p and q are smaller → go left
        if(root->val > p->val && root->val > q->val) {
            return lowestCommonAncestor(root->left, p, q);
        }

        // Both p and q are greater → go right
        else if(root->val < p->val && root->val < q->val) {
            return lowestCommonAncestor(root->right, p, q);
        }

        // They are on different sides OR root == p/q
        else {
            return root;
        }
    }
};
```

Your solution is **correct and optimal** for the BST approach. ✅

---

# Proper Dry Run

Consider:

```text
          6
        /   \
       2     8
      / \   / \
     0   4 7   9
        / \
       3   5
```

Take:

```text
p = 2
q = 8
```


### Step 1 — root = 6

Check:

```text
6 > 2 ✅
6 > 8 ❌
```

So Case 1 is false.

Check Case 2:

```text
6 < 2 ❌
6 < 8 ✅
```

Also false.

Therefore:

```text
else
```

executes.

Return:

```text
6
```

### Answer:

```text
6
```

---

# Another Dry Run

Take:

```text
p = 2
q = 4
```

Tree:

```text
          6
        /   \
       2     8
        \
         4
        / \
       3   5
```

### At root `6`

```text
6 > 2 ✅
6 > 4 ✅
```

Both are smaller.

Therefore:

```text
go LEFT
```

Now:

```text
root = 2
```


### At root `2`

```text
2 > 2 ❌
2 > 4 ❌
```

Case 1 false.

Case 2:

```text
2 < 2 ❌
2 < 4 ✅
```

false.

So:

```text
else
```

Return:

```text
2
```

### Answer:

```text
2
```

This makes sense because `2` itself is an ancestor of `4`.

---

# Another Important Dry Run

Take:

```text
p = 3
q = 5
```

At:

```text
        6
       /
      2
       \
        4
       / \
      3   5
```

### Root = 6

```text
6 > 3 ✅
6 > 5 ✅
```

Both smaller.

Go left.

```text
root = 2
```


### Root = 2

```text
2 < 3
2 < 5
```

Both greater.

Go right.

```text
root = 4
```


### Root = 4

```text
4 > 3
4 < 5
```

Now:

```text
3 < 4 < 5
```

They are on different sides.

Therefore:

```text
return 4;
```

### Answer:

```text
4
```


## Dry Run Table

For:

```text
p = 3
q = 5
```

| Current Root |  p |  q | Condition       | Action       |
| -----------: | -: | -: | --------------- | ------------ |
|            6 |  3 |  5 | Both smaller    | Go Left      |
|            2 |  3 |  5 | Both greater    | Go Right     |
|            4 |  3 |  5 | Different sides | **Return 4** |

---

# Why We Don't Need to Find Paths?

**Normal Binary Tree:**

* BST property nahi hoti.
* Value se decide nahi kar sakte ki `p/q` left mein hain ya right mein.
* Isliye potentially **left + right dono search** karne pad sakte hain.

**BST:**

* BST property: `Left < Root < Right`
* Isliye values dekhkar directly direction decide kar sakte hain:

  * `p, q < root` → **Left jao**
  * `p, q > root` → **Right jao**
  * Otherwise → **Current root hi LCA**

### Trick

> **Normal BT → Search required**
> **BST → Values se direction decide → Directly LCA tak jao**


---

# Why `else` Is Enough?

Your comment says:

```cpp
// agr p and p diverse h current node ke
```

It should be:

> **If p and q are on different sides of the current node, current node is LCA.**

But `else` does **more** than that.

It handles these situations:

### Situation 1

```text
p < root < q
```

### Situation 2

```text
q < root < p
```

### Situation 3

```text
root == p
```

### Situation 4

```text
root == q
```

All four mean:

```text
current root = LCA
```

So:

```cpp
else
    return root;
```

is correct.

---

#  Why `root == p` Means Root Is LCA?

Example:

```text
        6
       /
      2
       \
        4
```

Suppose:

```text
p = 2
q = 4
```

At root `2`:

```text
root == p
```

Since `2` is already an ancestor of `4`, the LCA is:

```text
2
```

That's why we don't need a separate condition.

---

# Recursive Flow

Your algorithm can be visualized as:

```text
                  root
                    |
          ┌─────────┴─────────┐
          ↓                   ↓
     p,q < root          p,q > root
          ↓                   ↓
        LEFT                RIGHT
          \                   /
           \                 /
            └──────┬────────┘
                   ↓
          Different sides
          OR root == p/q
                   ↓
                RETURN
```

---

# Complexity

Let `H` = height of BST.

At every step, we go to only **one subtree**.

Therefore:

### Time

```text
O(H)
```

Balanced BST:

```text
O(log N)
```

Worst-case skewed BST:

```text
O(N)
```

### Space

Because of recursion:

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

### Final:

```text
Time  = O(H)
Space = O(H)
```

---

# Iterative Version

Since recursion is not actually necessary, we can also write:

```cpp
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root,
                                   TreeNode* p,
                                   TreeNode* q) {

        while(root) {

            if(root->val > p->val &&
               root->val > q->val) {

                root = root->left;
            }

            else if(root->val < p->val &&
                    root->val < q->val) {

                root = root->right;
            }

            else {
                return root;
            }
        }

        return NULL;
    }
};
```

### Complexity

```text
Time  = O(H)
Space = O(1)
```

This is **space-optimal** because there is no recursion stack.

---

# Recursive vs Iterative

| Approach  |   Time |      Space |
| --------- | -----: | ---------: |
| Recursive | `O(H)` |     `O(H)` |
| Iterative | `O(H)` | **`O(1)`** |

For interviews, know both, but your recursive solution is completely fine.
