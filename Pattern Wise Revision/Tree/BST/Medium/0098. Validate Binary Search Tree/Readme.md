# 📝 LeetCode 98 — Validate Binary Search Tree

### 🔗 GFG Equivalent — Check for BST

[GFG — Check for BST](https://www.geeksforgeeks.org/problems/check-for-bst/1?utm_source=chatgpt.com)

### 🔗 LeetCode 98

[LeetCode 98 — Validate Binary Search Tree](https://leetcode.com/problems/validate-binary-search-tree/?utm_source=chatgpt.com)

> **GFG “Check for BST” and LeetCode 98 “Validate Binary Search Tree” are the same core problem.**

---

# Problem Statement

Given the root of a binary tree, check whether it is a **valid Binary Search Tree (BST)**.

A BST follows:

```text
        Root
       /    \
    Smaller Greater
```

For every node:

```text
Left Subtree < Root < Right Subtree
```

And both subtrees must also satisfy the same BST property.

Return:

```text
true  → Valid BST
false → Not a BST
```

---

# Main Observation

The most important property used in **both solutions**:

> **Inorder traversal of a valid BST is strictly increasing.**

Inorder:

```text
Left → Root → Right
```

Example:

```text
        2
       / \
      1   3
```

Inorder:

```text
1 → 2 → 3
```

Since:

```text
1 < 2 < 3
```

✅ Valid BST.

---

# Two Solutions

You have implemented **two versions of the same idea**:

### Solution 1

```text
Inorder → Store in Vector → Check Sorted
```

### Solution 2 ⭐

```text
Inorder → Compare with Previous → Don't Store Vector
```

The second solution is more **space efficient**.

---

# ═══════════════════════════════════════

# APPROACH 1 — Inorder + Vector

# ═══════════════════════════════════════

## Idea

First perform inorder traversal and store all values:

```cpp
vector<int> ans;
```

Then check whether the vector is strictly increasing.

### Flow

```text
Binary Tree
    ↓
Inorder Traversal
    ↓
Store in Vector
    ↓
[1, 2, 3, 4, 5]
    ↓
Check consecutive elements
    ↓
Strictly Increasing?
    ↓
Yes → BST
No  → Not BST
```

---

# Code

```cpp
class Solution {
public:

    void inorder(TreeNode* root, vector<int>& ans) {

        if(!root)
            return;

        inorder(root->left, ans);

        ans.push_back(root->val);

        inorder(root->right, ans);
    }

    bool isValidBST(TreeNode* root) {

        vector<int> ans;

        inorder(root, ans);

        for(int i = 1; i < ans.size(); i++) {

            if(ans[i] <= ans[i-1])
                return false;
        }

        return true;
    }
};
```

---

# Step-by-Step Explanation

### Step 1 — Create vector

```cpp
vector<int> ans;
```

This will store inorder traversal.



### Step 2 — Inorder Traversal

```cpp
inorder(root, ans);
```

Traversal:

```text
Left → Root → Right
```

For:

```text
        5
       / \
      3   7
     / \ / \
    2  4 6  8
```

we get:

```text
ans = [2, 3, 4, 5, 6, 7, 8]
```


### Step 3 — Check Sorted Order

```cpp
for(int i = 1; i < ans.size(); i++)
```

Start from `1` because we compare:

```cpp
ans[i]
```

with:

```cpp
ans[i-1]
```

For example:

```text
i = 1
ans[1] vs ans[0]

i = 2
ans[2] vs ans[1]

i = 3
ans[3] vs ans[2]
```


### Step 4 — Invalid Condition

```cpp
if(ans[i] <= ans[i-1])
    return false;
```

We need:

```text
ans[i] > ans[i-1]
```

because inorder must be **strictly increasing**.

---

# Dry Run — Approach 1

Tree:

```text
        5
       / \
      3   7
     / \
    2   4
```

### Inorder

```text
2 → 3 → 4 → 5 → 7
```

Vector:

```text
[2, 3, 4, 5, 7]
```

Now check:

| `i` | `ans[i-1]` | `ans[i]` | Check     |
| --: | ---------: | -------: | --------- |
|   1 |          2 |        3 | `3 > 2` ✅ |
|   2 |          3 |        4 | `4 > 3` ✅ |
|   3 |          4 |        5 | `5 > 4` ✅ |
|   4 |          5 |        7 | `7 > 5` ✅ |

Return:

```text
true
```

## Invalid Example — Approach 1

```text
        5
       / \
      1   4
         / \
        3   6
```

Inorder:

```text
1 → 5 → 3 → 4 → 6
```

Vector:

```text
[1, 5, 3, 4, 6]
```

Check:

```text
5 > 1 ✅
3 > 5 ❌
```

Therefore:

```cpp
return false;
```

## Complexity — Approach 1

### Time

Inorder visits every node:

```text
O(N)
```

Then vector is traversed again:

```text
O(N)
```

Overall:

```text
O(N)
```

### Space

Vector stores all `N` nodes:

```text
O(N)
```

Recursion stack:

```text
O(H)
```

Overall auxiliary space is dominated by:

```text
O(N)
```

---

# ═══════════════════════════════════════

# APPROACH 2 — Inorder + Previous Value

# ═══════════════════════════════════════

# Idea

We don't actually need the whole inorder array.

We only need to know:

> **What was the previous value visited in inorder?**

So instead of:

```text
1 2 3 4 5
```

storing everything, we do:

```text
current vs previous
```

### Flow

```text
Inorder
   ↓
Previous value
   ↓
Compare current with previous
   ↓
current > previous ?
   ↓
Yes → Update previous
No  → false
```

---

# Code

```cpp
class Solution {
public:

    bool BST(TreeNode* root, long long &prev) {

        if(!root)
            return true;

        // Left
        bool l = BST(root->left, prev);

        if(l == false)
            return false;

        // Current
        if(root->val <= prev)
            return false;

        prev = root->val;

        // Right
        return BST(root->right, prev);
    }

    bool isValidBST(TreeNode* root) {

        long long prev = LLONG_MIN;

        return BST(root, prev);
    }
};
```

---

# Why `long long prev`?

You used:

```cpp
long long prev = LLONG_MIN;
```

This avoids the problem of using:

```cpp
INT_MIN
```

LeetCode allows node values as low as:

```text
-2147483648
```

which is `INT_MIN`.

If you use:

```cpp
int prev = INT_MIN;
```

and the first node itself is `INT_MIN`, then:

```text
INT_MIN <= INT_MIN
```

would incorrectly return `false`.

With:

```cpp
long long prev = LLONG_MIN;
```

we have:

```text
INT_MIN > LLONG_MIN
```

so the first valid node passes.

### Example

```text
        0
       /
-2147483648
```

Inorder:

```text
-2147483648 → 0
```

Valid BST ✅

And:

```text
LLONG_MIN < -2147483648
```

so the comparison works correctly.

---

# Why `long long &prev`?

```cpp
bool BST(TreeNode* root, long long &prev)
```

`&` means **pass by reference**.

We need the **same `prev` variable** throughout recursion.

Suppose inorder is:

```text
1 → 2 → 3
```

Initially:

```text
prev = LLONG_MIN
```

After visiting `1`:

```text
prev = 1
```

After visiting `2`:

```text
prev = 2
```

After visiting `3`:

```text
prev = 3
```

Every recursive call sees the updated value.

### 🧠 Simple Meaning

> `long long &prev` = **same previous value is maintained across all recursive calls.**

---

# Why `bool l`?

```cpp
bool l = BST(root->left, prev);
```

We first check the left subtree.

If left subtree is invalid:

```cpp
if(l == false)
    return false;
```

We stop immediately.

There is no reason to check the remaining nodes.

You can also write this more cleanly:

```cpp
if(!BST(root->left, prev))
    return false;
```

---

# Current Node Check

```cpp
if(root->val <= prev)
    return false;
```

This means:

```text
Current must be greater than Previous
```

### Valid

```text
prev = 3
current = 5

5 > 3 ✅
```

### Invalid

```text
prev = 5
current = 3

3 <= 5 ❌
```

---

# Update `prev`

```cpp
prev = root->val;
```

Once the current node is valid:

```text
Current becomes Previous
```

Example:

```text
Inorder:

1 → 2 → 3
```

```text
Visit 1:
prev = 1

Visit 2:
prev = 2

Visit 3:
prev = 3
```

---

# Right Subtree

```cpp
return BST(root->right, prev);
```

After:

```text
Left → Current
```

we process:

```text
Right
```

So complete inorder is:

```text
Left → Root → Right
```

---

# Dry Run — Approach 2

Tree:

```text
        5
       / \
      3   7
     / \
    2   4
```

Initial:

```text
prev = LLONG_MIN
```

### Visit 2

```text
current = 2
prev = LLONG_MIN

2 > LLONG_MIN ✅

prev = 2
```

### Visit 3

```text
current = 3
prev = 2

3 > 2 ✅

prev = 3
```

### Visit 4

```text
current = 4
prev = 3

4 > 3 ✅

prev = 4
```

### Visit 5

```text
current = 5
prev = 4

5 > 4 ✅

prev = 5
```

### Visit 7

```text
current = 7
prev = 5

7 > 5 ✅

prev = 7
```

Final:

```text
true
```

---

# Approach 1 vs Approach 2

| Feature                     | Approach 1      | Approach 2 ⭐     |
| --------------------------- | --------------- | ---------------- |
| Inorder traversal           | ✅               | ✅                |
| Stores all values           | ✅               | ❌                |
| Uses vector                 | ✅               | ❌                |
| Compares consecutive values | After traversal | During traversal |
| Time                        | `O(N)`          | `O(N)`           |
| Extra space                 | `O(N)`          | `O(H)`           |
| Easy to understand          | ⭐⭐⭐⭐⭐           | ⭐⭐⭐⭐             |
| Space efficient             | ❌               | ✅                |

---

# Why Approach 2 Is Better?

Both have:

```text
Time = O(N)
```

But Approach 1 stores:

```text
[1, 2, 3, 4, 5, ..., N]
```

So:

```text
Space = O(N)
```

Approach 2 stores only:

```text
prev
```

and recursion stack:

```text
Space = O(H)
```

Therefore:

### ⭐ Approach 2 is the better optimized solution.

---

# One Important Difference in Initialization

### Approach 1

No special initial value needed:

```cpp
vector<int> ans;
```

because we compare only after collecting the entire traversal.


### Approach 2

We need an initial previous value:

```cpp
long long prev = LLONG_MIN;
```

because the first node has no previous node.

---

# 22. Why `<=`?

You use:

```cpp
if(root->val <= prev)
```

This is correct because BST values must be **strictly increasing** in inorder.

Valid:

```text
1 2 3 4
```

Invalid:

```text
1 2 2 3
```

Because:

```text
2 <= 2
```

❌

So:

```cpp
current <= previous
```

means:

```text
Not a BST
```
