

# 📝 Leetcode 1305 -  All Elements in Two Binary Search Trees

### Leetcode Link

[1305. All Elements in Two Binary Search Trees](https://leetcode.com/problems/all-elements-in-two-binary-search-trees/?utm_source=chatgpt.com)

#### GFG Link 

[Merge two BST 's](https://www.geeksforgeeks.org/problems/merge-two-bst-s/1)

### Both Questions are same.
---

#  Problem Statement

Given two **Binary Search Trees**, return a single array containing **all elements from both BSTs in sorted order**.

### Example

```text
BST 1:                 BST 2:

      2                     1
     / \                     \
    1   4                     3
```

Inorder of BST 1:

```text
[1, 2, 4]
```

Inorder of BST 2:

```text
[1, 3]
```

Now merge both sorted arrays:

```text
[1, 1, 2, 3, 4]
```

### Answer

```text
[1, 1, 2, 3, 4]
```

---

# Core Concept ⭐

The most important observation is:

> **Inorder traversal of a BST gives elements in sorted order.**

So instead of directly merging two trees:

```text
BST 1 ──→ ?
BST 2 ──→ ?
```

we convert them into sorted arrays:

```text
BST 1
  ↓
Inorder
  ↓
Sorted Array A


BST 2
  ↓
Inorder
  ↓
Sorted Array B
```

Then:

```text
Sorted A + Sorted B
        ↓
   Two Pointer
        ↓
Merged Sorted Array
```



# Diagram

Consider:

```text
BST 1                         BST 2

       2                           1
      / \                           \
     1   4                           3
```

### Inorder BST 1

```text
       2
      / \
     1   4

Left → Root → Right

1 → 2 → 4
```

Therefore:

```text
A = [1, 2, 4]
```

### Inorder BST 2

```text
       1
        \
         3

1 → 3
```

Therefore:

```text
B = [1, 3]
```

Now:

```text
A = [1, 2, 4]
      ↑
      i

B = [1, 3]
      ↑
      j
```

We merge them.

---

# Why Two Pointers?

Both arrays are already sorted.

```text
A = [1, 2, 4]
B = [1, 3]
```

So we don't need to compare every element with every other element.

We only compare:

```text
A[i] vs B[j]
```

Whichever is smaller, put it into `ans`.

### Rule

```text
if A[i] < B[j]
        ↓
   add A[i]
        ↓
      i++


else
        ↓
   add B[j]
        ↓
      j++
```

### Important

Your code uses:

```cpp
else
    ans.push_back(b[j]);
```

So when:

```text
A[i] == B[j]
```

it chooses `B[j]`.

This is completely fine because both values are equal.

For example:

```text
A[i] = 2
B[j] = 2
```

Whether we add A's `2` or B's `2`, result is the same:

```text
... 2 ...
```

---

# Code

```cpp
class Solution {
public:

    void inorder(TreeNode* root, vector<int>& arr) {
        if (!root)
            return;

        inorder(root->left, arr);

        arr.push_back(root->val);

        inorder(root->right, arr);
    }

    vector<int> getAllElements(TreeNode* root1, TreeNode* root2) {

        vector<int> a, b;

        // Convert both BSTs into sorted arrays
        inorder(root1, a);
        inorder(root2, b);

        vector<int> ans;

        int i = 0;
        int j = 0;

        // Merge two sorted arrays
        while (i < a.size() && j < b.size()) {

            if (a[i] < b[j]) {
                ans.push_back(a[i]);
                i++;
            }
            else {
                ans.push_back(b[j]);
                j++;
            }
        }

        // Remaining elements of a
        while (i < a.size()) {
            ans.push_back(a[i]);
            i++;
        }

        // Remaining elements of b
        while (j < b.size()) {
            ans.push_back(b[j]);
            j++;
        }

        return ans;
    }
};
```

---

# Complete Dry Run

Let's take:

```text
BST 1:

       2
      / \
     1   4


BST 2:

       1
        \
         3
```

After inorder:

```text
A = [1, 2, 4]
B = [1, 3]
```

Initially:

```text
i = 0
j = 0
ans = []
```


## Step 1

```text
A[i] = 1
B[j] = 1
```

Condition:

```cpp
1 < 1
```

False.

So `else` executes:

```cpp
ans.push_back(b[j]);
j++;
```

Result:

```text
ans = [1]
```

Pointers:

```text
A = [1, 2, 4]
      ↑
      i

B = [1, 3]
         ↑
         j
```


## Step 2

Now:

```text
A[i] = 1
B[j] = 3
```

Check:

```text
1 < 3
```

True.

So:

```cpp
ans.push_back(a[i]);
i++;
```

Result:

```text
ans = [1, 1]
```


## Step 3

Now:

```text
A[i] = 2
B[j] = 3
```

```text
2 < 3
```

True.

Add `2`:

```text
ans = [1, 1, 2]
```

Then:

```text
i++
```


## Step 4

Now:

```text
A[i] = 4
B[j] = 3
```

```text
4 < 3
```

False.

So:

```text
add B[j]
```

```text
ans = [1, 1, 2, 3]
j++
```

Now:

```text
j = 2
```

Array B is finished.


## Step 5 — Remaining Elements ⭐

Main loop condition:

```cpp
while(i < a.size() && j < b.size())
```

fails because:

```text
j == b.size()
```

But A still has:

```text
[4]
```

So we need:

```cpp
while(i < a.size())
```

Add remaining elements:

```text
ans = [1, 1, 2, 3, 4]
```



## ✅ Final Answer

```text
[1, 1, 2, 3, 4]
```

---

# ⭐ Why Do We Need the Two Extra While Loops?

This is a very important point.

Main loop:

```cpp
while(i < a.size() && j < b.size())
```

runs only while **both arrays have elements**.

Suppose:

```text
A = [1, 2, 10, 20]
B = [3, 4]
```

After merging:

```text
1, 2, 3, 4
```

Now B is finished.

But A still contains:

```text
10, 20
```

So:

```cpp
while(i < a.size()) {
    ans.push_back(a[i]);
    i++;
}
```

adds:

```text
10, 20
```

Similarly, if A finishes first, we need:

```cpp
while(j < b.size()) {
    ans.push_back(b[j]);
    j++;
}
```

### Easy Trick

> **Main loop compares both; extra loops handle the leftover elements.**

---

# Why Can We Directly Add Remaining Elements?

Suppose:

```text
A = [1, 2, 4, 7, 10]
B = [3, 5]
```

After processing:

```text
1, 2, 3, 4, 5
```

B is finished.

Remaining A:

```text
7, 10
```

Since A was already sorted:

```text
7 < 10
```

And B has nothing left.

Therefore simply append:

```text
7, 10
```

No more comparison is required.

---

# Full Flow Diagram

```text
                Two BSTs
                   │
          ┌────────┴────────┐
          ↓                 ↓
        BST 1             BST 2
          │                 │
          ↓                 ↓
      Inorder            Inorder
          │                 │
          ↓                 ↓
     Sorted Array A     Sorted Array B
          │                 │
          └────────┬────────┘
                   ↓
              Two Pointers
                   │
                   ↓
            Compare A[i], B[j]
                   │
          ┌────────┴────────┐
          ↓                 ↓
       Smaller            Smaller
          ↓                 ↓
       Add it             Add it
       move pointer       move pointer
          │                 │
          └────────┬────────┘
                   ↓
             One array ends
                   ↓
          Add remaining elements
                   ↓
             Sorted Answer
```

---



## Time Complexity

Let:

```text
N = nodes in BST 1
M = nodes in BST 2
```

### Inorder Traversal

```text
O(N + M)
```

### Merge

```text
O(N + M)
```

Therefore:

```text
Time = O(N + M)
```

## Space Complexity

Arrays:

```text
A → O(N)
B → O(M)
Answer → O(N + M)
```

So overall auxiliary/output-related storage is:

```text
Space = O(N + M)
```

The recursive inorder traversal also uses recursion stack up to tree height.

