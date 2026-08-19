

# 📝 Leetcode 99 - Recover Binary Search Tree

### 🔗 Question Links

**LeetCode:** [99. Recover Binary Search Tree](https://leetcode.com/problems/recover-binary-search-tree/?utm_source=chatgpt.com) (Medium)

**GFG:** [Fixing Two nodes of a BST](https://www.geeksforgeeks.org/problems/fixing-two-nodes-of-a-bst/1?utm_source=chatgpt.com) (Hard)

---

# Problem Statement

Given a **Binary Search Tree**, exactly **two nodes have been swapped by mistake**.

We have to **recover the BST** by swapping their values back.

### Important

We should **not change the structure of the tree**.

Only:

```text
Node values
   ↓
Swap back
```

---

# Main BST Property

BST ka inorder traversal hamesha:

```text
LEFT → ROOT → RIGHT
```

and gives:

```text
Sorted Order
```

For a correct BST:

```text
1 → 2 → 3 → 4 → 5 → 6 → 7
```

So:

```text
prev->val < current->val
```

should always be true.

---

# 🚨 What Happens When Two Nodes Are Swapped?

Suppose correct BST inorder should be:

```text
1 2 3 4 5 6 7
```

But `2` and `6` got swapped:

```text
1 6 3 4 5 2 7
```

Now look at adjacent elements:

```text
1 < 6 ✅
6 > 3 ❌
3 < 4 ✅
4 < 5 ✅
5 > 2 ❌
2 < 7 ✅
```

We found **two violations/inversions**:

```text
6 > 3
5 > 2
```

These violations help us identify the two wrong nodes.

---

# ⭐ Core Concept

During inorder traversal, maintain:

```cpp
prev
```

which represents the **previously visited node**.

At every node:

```cpp
if(prev->val > root->val)
```

then:

```text
BST property violated ❌
```

We record the wrong nodes.

### Main logic

```text
Previous > Current
      ↓
   Inversion
      ↓
Find swapped nodes
      ↓
Swap their values
      ↓
BST recovered
```

---

# 🧩 Visual Understanding

Correct BST:

```text
          4
        /   \
       2     6
      / \   / \
     1   3 5   7
```

Inorder:

```text
1 → 2 → 3 → 4 → 5 → 6 → 7
```

Now suppose `2` and `6` are swapped:

```text
          4
        /   \
       6     2
      / \   / \
     1   3 5   7
```

Inorder becomes:

```text
1 → 6 → 3 → 4 → 5 → 2 → 7
```

Notice:

```text
1 < 6
    ↓
    6 > 3 ❌

3 < 4
4 < 5
5 > 2 ❌

2 < 7
```

So:

```text
6 → wrong node
2 → wrong node
```

Swap:

```text
6 ↔ 2
```

BST fixed.

---

# 🔥 Method 1 — Recursive Inorder

Your first method uses:

```text
Inorder Traversal
+
Previous Node
+
Find Inversions
```

This is the **easier and most important approach to understand first**.

---

# Method 1 Code

```cpp
class Solution {
public:

    TreeNode* first = NULL;
    TreeNode* second = NULL;
    TreeNode* prev = NULL;

    void inorder(TreeNode* root) {

        if (!root)
            return;

        // Left
        inorder(root->left);

        // Current
        if (prev != NULL && prev->val > root->val) {

            // First inversion
            if (first == NULL) {
                first = prev;
            }

            // Second inversion
            second = root;
        }

        prev = root;

        // Right
        inorder(root->right);
    }

    void recoverTree(TreeNode* root) {

        inorder(root);

        swap(first->val, second->val);
    }
};
```

---

# 🔍 Important Variables

There are only **3 important pointers**:

```text
first
second
prev
```

### `prev`

```text
Previous node in inorder
```

### `first`

```text
First wrong node
```

### `second`

```text
Second wrong node
```

---

# ⭐ Why `prev` Is Needed?

Inorder sequence ko compare karna hai:

```text
previous value
       vs
current value
```

Example:

```text
1 → 6 → 3 → 4 → 5 → 2 → 7
```

When we reach `3`:

```text
prev = 6
current = 3
```

Check:

```text
6 > 3
```

Violation!

Without `prev`, we wouldn't know the previous inorder value.

---

# 🚨 Inversion Condition

This is the most important line:

```cpp
if (prev != NULL && prev->val > root->val)
```

Meaning:

```text
Previous value > Current value
```

For a valid BST inorder:

```text
Previous < Current
```

So:

```text
prev > current
     ↓
BST property broken
```

---

# ⭐ First Inversion

Code:

```cpp
if (first == NULL) {
    first = prev;
}
```

Suppose:

```text
1 6 3 4 5 2 7
```

First violation:

```text
6 > 3
```

Then:

```text
first = 6
second = 3
```

But code specifically does:

```text
first = prev
```

so:

```text
first = 6
```

---

# ⭐ Second Inversion

Later:

```text
5 > 2
```

Again violation.

But:

```cpp
if (first == NULL)
```

is now false.

So `first` remains:

```text
6
```

And:

```cpp
second = root;
```

becomes:

```text
second = 2
```

Therefore:

```text
first = 6
second = 2
```

Finally:

```cpp
swap(first->val, second->val);
```

---

# Method 1 — Detailed Dry Run

Take:

```text
          4
        /   \
       6     2
      / \   / \
     1   3 5   7
```

Inorder:

```text
1 → 6 → 3 → 4 → 5 → 2 → 7
```

## Step 1 — Visit `1`

```text
prev = NULL
current = 1
```

No comparison possible.

```text
prev = 1
```

## Step 2 — Visit `6`

```text
prev = 1
current = 6
```

Check:

```text
1 > 6 ❌
```

No violation.

```text
prev = 6
```


## Step 3 ⭐ — Visit `3`

```text
prev = 6
current = 3
```

Check:

```text
6 > 3 ✅
```

First inversion.

So:

```text
first = 6
second = 3
```

Then:

```text
prev = 3
```


## Step 4 — Visit `4`

```text
prev = 3
current = 4
```

```text
3 > 4 ❌
```

No violation.

```text
prev = 4
```

## Step 5 — Visit `5`

```text
prev = 4
current = 5
```

```text
4 > 5 ❌
```

No violation.

```text
prev = 5
```


## Step 6 ⭐ — Visit `2`

```text
prev = 5
current = 2
```

Check:

```text
5 > 2 ✅
```

Second inversion.

`first` already exists:

```text
first = 6
```

Update:

```text
second = 2
```

Then:

```text
prev = 2
```

## Step 7 — Visit `7`

```text
prev = 2
current = 7
```

```text
2 > 7 ❌
```

Done.

---

# 📊 Dry Run Table

| Current | Previous | Check     | Action                    |
| ------: | -------: | --------- | ------------------------- |
|       1 |     NULL | —         | `prev = 1`                |
|       6 |        1 | `1 > 6 ❌` | `prev = 6`                |
|       3 |        6 | `6 > 3 ✅` | `first = 6`, `second = 3` |
|       4 |        3 | `3 > 4 ❌` | —                         |
|       5 |        4 | `4 > 5 ❌` | —                         |
|       2 |        5 | `5 > 2 ✅` | `second = 2`              |
|       7 |        2 | `2 > 7 ❌` | —                         |

Final:

```text
first  = 6
second = 2
```

Swap:

```text
6 ↔ 2
```

---

# After Recovery

Before:

```text
          4
        /   \
       6     2
      / \   / \
     1   3 5   7
```

After swapping values:

```text
          4
        /   \
       2     6
      / \   / \
     1   3 5   7
```

Inorder:

```text
1 → 2 → 3 → 4 → 5 → 6 → 7
```

✅ Sorted.

Therefore BST recovered.

---

# Important Case — Adjacent Swapped Nodes

There is another important situation.

Suppose correct inorder:

```text
1 2 3 4 5
```

Swap adjacent values `3` and `4`:

```text
1 2 4 3 5
```

Only one inversion:

```text
4 > 3
```

Here:

```text
first = 4
second = 3
```

Only **one inversion** occurs.

### Important

That's why we cannot assume there will always be exactly two violations.

There can be:

```text
1 inversion
```

or:

```text
2 inversions
```

depending on whether swapped nodes were adjacent in inorder.

---

# Why `second = root` Every Time?

This line:

```cpp
second = root;
```

is outside:

```cpp
if(first == NULL)
```

So every inversion updates `second`.

Example:

```text
1 6 3 4 5 2 7
```

First inversion:

```text
6 > 3

first = 6
second = 3
```

Second inversion:

```text
5 > 2

first = 6
second = 2
```

So final `second` becomes the correct swapped node.

### Trick

> **First inversion → lock `first`; every inversion → update `second`.**

---

# Why We Don't Store the Inorder Array?

We could do:

```text
BST
 ↓
Inorder Array
 ↓
Find violations
 ↓
Swap
```

But your method directly compares:

```text
prev ↔ current
```

during traversal.

So no extra inorder array is required.

This makes it more space efficient.

---

# ⏱️ Complexity — Method 1

Every node is visited once.

```text
Time = O(N)
```

Recursion stack:

```text
Space = O(H)
```

where `H` = height of tree.

Balanced BST:

```text
O(log N)
```

Worst-case skewed tree:

```text
O(N)
```

### Final

```text
Time  → O(N)
Space → O(H)
```

---
---
---

# Method 2 — Morris Traversal ⭐⭐⭐

Your second method is an **optimized Morris Inorder Traversal**.

Main purpose:

> **Perform inorder traversal without recursion and without an explicit stack.**

Normal recursive inorder:

```text
Recursion Stack
      ↓
   O(H) space
```

Morris:

```text
No stack
No recursion
      ↓
O(1) auxiliary space
```

This is the important reason for Method 2.

---

# Morris Traversal Concept

Normal inorder:

```text
LEFT → ROOT → RIGHT
```

Problem:

Without recursion/stack, after going left, how do we return to the root?

Morris solves this by temporarily creating a:

> **Thread**

from the **rightmost node of the left subtree** back to the current root.

---

# 🧩 Morris Diagram

Consider:

```text
          4
        /   \
       2     6
      / \   / \
     1   3 5   7
```

At node `4`:

```text
left subtree exists
```

Find rightmost node of left subtree:

```text
        4
       /
      2
     / \
    1   3
         ↑
       rightmost
```

Rightmost node is:

```text
3
```

Create temporary link:

```text
3 → 4
```

So:

```text
       4
      /
     2
    / \
   1   3
        \
         ─────→ 4
```

Now we can return to `4` without stack/recursion.

---

# ⭐ Morris Has Two Main Cases

Your code:

```cpp
while(root)
```

At every step:

### Case 1

```text
root->left == NULL
```

### Case 2

```text
root->left != NULL
```

Let's understand both carefully.

# Case 1 — Left Doesn't Exist

Code:

```cpp
if(!root->left)
```

Suppose current node:

```text
    5
     \
      6
```

There is no left subtree.

Therefore current node itself is the next inorder node.

Your code:

```cpp
last = persent;
persent = root;
```

Meaning:

```text
last    = previous inorder node
persent = current inorder node
```

Then check:

```cpp
if(last && last->val > persent->val)
```

This is exactly the same inversion check as Method 1.

Finally:

```cpp
root = root->right;
```

Because:

```text
No left
 ↓
Process current
 ↓
Go right
```

#  Case 2 — Left Exists

```cpp
else
```

Now:

```text
root->left != NULL
```

We need to find the **rightmost node in the left subtree**.

Code:

```cpp
curr = root->left;

while(curr->right && curr->right != root)
    curr = curr->right;
```

### Why?

We want:

```text
predecessor = rightmost node in left subtree
```

For:

```text
          4
        /
       2
      / \
     1   3
```

The inorder predecessor of `4` is:

```text
3
```

---

# ⭐ Two Possibilities After Finding `curr`

After this loop:

```text
curr
```

can have:

### Case A

```cpp
if(!curr->right)
```

Meaning:

```text
Thread doesn't exist yet.
```

So create one:

```cpp
curr->right = root;
```

Then:

```cpp
root = root->left;
```


### Case B

```cpp
else
```

Meaning:

```text
curr->right == root
```

The thread already exists.

That means:

> **Left subtree has already been traversed.**

So remove the thread:

```cpp
curr->right = NULL;
```

Then process current root.

---

# 🧠 Morris Traversal Flow

```text
                Current Node
                     │
             Does left exist?
                /          \
              NO            YES
              ↓              ↓
        Process Node    Find predecessor
              ↓              │
           Go right      Thread exists?
                         /          \
                       NO            YES
                       ↓              ↓
                 Create thread    Remove thread
                       ↓              ↓
                  Go left       Process node
                                      ↓
                                   Go right
```

---

# 🔥 Method 2 Code Explained

Important part:

```cpp
TreeNode* curr = NULL;
TreeNode* first = NULL;
TreeNode* second = NULL;
TreeNode* last = NULL;
TreeNode* persent = NULL;
```

### `curr`

Used for:

```text
Finding inorder predecessor
```

### `first`

First wrong node.

### `second`

Second wrong node.

### `last`

Previous inorder node.

### `persent`

Current inorder node.

So:

```text
last → previous
persent → current
```

---

# ⭐ `last` and `persent` Logic

This:

```cpp
last = persent;
persent = root;
```

is basically:

```text
previous = current
current = next node
```

Then:

```cpp
if(last && last->val > persent->val)
```

checks:

```text
previous > current
```

Exactly like Method 1:

```cpp
if(prev != NULL && prev->val > root->val)
```

### Key Insight

**Method 1 and Method 2 use the exact same inversion logic.**

Only traversal mechanism changes:

```text
Method 1 → Recursive Inorder
Method 2 → Morris Inorder
```

---

# 🧪 Method 2 Dry Run

Use the same broken tree:

```text
          4
        /   \
       6     2
      / \   / \
     1   3 5   7
```

Expected inorder:

```text
1 → 6 → 3 → 4 → 5 → 2 → 7
```


## Step 1 — Root = 4

`4` has left subtree.

Find predecessor:

```text
4
/
6
/ \
1  3
```

Rightmost node:

```text
3
```

Currently:

```text
3->right = NULL
```

So create thread:

```text
3->right = 4
```

Then:

```text
root = root->left
```

Now:

```text
root = 6
```

##  Step 2 — Root = 6

`6` has left child `1`.

Find predecessor:

```text
6
/
1
 \
  3
```

Rightmost node:

```text
3
```

But now:

```text
3->right == 4
```

not `6`.

So wait — because of the temporary thread created earlier, this traversal is operating through the modified structure. The predecessor search follows the right links until it reaches the current root; if it encounters a thread to another ancestor, it stops at that point rather than following it indefinitely. In a full Morris walkthrough, this is why the exact predecessor logic and current-root relationship matter.

For your code, the key invariant is:

```text
curr->right == root
```

means the left subtree of the **current root** has already been traversed.

For the root `6`, the relevant predecessor is `1` because `6`'s left subtree is just:

```text
1
```

and `1` has no right child.

So:

```text
1->right = 6
```

and:

```text
root = 1
```


## Step 3 — Root = 1

`1` has no left child.

So process `1`.

Initially:

```text
last = NULL
persent = 1
```

No inversion.

Then:

```text
root = root->right
```

Because of Morris threading:

```text
1 → 6
```

So:

```text
root = 6
```


##  Step 4 — Return to 6

Now `6` has left subtree, and its predecessor `1` has:

```text
1->right == 6
```

Therefore:

```cpp
curr->right = root;
```

condition is false because the thread already exists.

So:

```cpp
curr->right = NULL;
```

Remove temporary thread.

Now process `6`.

Previous:

```text
last = 1
```

Current:

```text
persent = 6
```

Check:

```text
1 > 6 ❌
```

Then:

```text
root = 6->right
```

So:

```text
root = 3
```


## Step 5 ⭐ — Root = 3

`3` has no left child.

Process:

```text
last = 6
persent = 3
```

Check:

```text
6 > 3 ✅
```

First inversion.

```text
first = 6
second = 3
```

Then:

```text
root = 3->right
```

Because of the thread:

```text
3 → 4
```

So:

```text
root = 4
```

## Step 6 — Root = 4 Again

Now we return to `4` through its thread.

Find predecessor:

```text
curr = 6
```

Rightmost node of `4`'s left subtree is `3`.

And:

```text
3->right == 4
```

So remove thread:

```cpp
curr->right = NULL;
```

Now process `4`.

```text
last = 3
persent = 4
```

Check:

```text
3 > 4 ❌
```

Then:

```text
root = 4->right
```

So:

```text
root = 2
```

## Step 7 ⭐ — Root = 2

`2` has left child `5`.

Actually, in the chosen broken tree, the right subtree under `4` is the node `2`, with left child `5` and right child `7`.

So its predecessor is:

```text
5
```

Create thread:

```text
5 → 2
```

Then go left:

```text
root = 5
```


## Step 8 — Root = 5

No left child.

Process:

```text
last = 4
persent = 5
```

Check:

```text
4 > 5 ❌
```

Then:

```text
root = 5->right
```

Thread takes us back to:

```text
2
```


## Step 9 ⭐ — Root = 2 Again

Now predecessor `5` has:

```text
5->right == 2
```

So remove thread:

```cpp
5->right = NULL;
```

Process `2`.

```text
last = 5
persent = 2
```

Check:

```text
5 > 2 ✅
```

Second inversion.

We already have:

```text
first = 6
```

So:

```text
second = 2
```

Then:

```text
root = 2->right
```

So:

```text
root = 7
```

## Step 10 — Root = 7

No left.

Process:

```text
last = 2
persent = 7
```

Check:

```text
2 > 7 ❌
```

Done.

Final:

```text
first = 6
second = 2
```

Swap:

```cpp
swap(first->val, second->val);
```

BST recovered.

---

# 📊 Method 2 Dry Run Summary

Inorder sequence:

```text
1 → 6 → 3 → 4 → 5 → 2 → 7
```

| Current | Previous | Violation? | `first` | `second` |
| ------: | -------: | ---------- | ------: | -------: |
|       1 |        — | —          |       — |        — |
|       6 |        1 | ❌          |       — |        — |
|       3 |        6 | ✅          |       6 |        3 |
|       4 |        3 | ❌          |       6 |        3 |
|       5 |        4 | ❌          |       6 |        3 |
|       2 |        5 | ✅          |       6 |        2 |
|       7 |        2 | ❌          |       6 |        2 |

Final:

```text
first  = 6
second = 2
```

Swap:

```text
6 ↔ 2
```

---

# ⭐ Method 1 vs Method 2

|                 | Method 1          | Method 2 ⭐     |
| --------------- | ----------------- | -------------- |
| Traversal       | Recursive Inorder | Morris Inorder |
| Stack           | Recursion stack   | No stack       |
| Extra space     | `O(H)`            | `O(1)`         |
| Time            | `O(N)`            | `O(N)`         |
| Inversion logic | Same              | Same           |
| Easier          | ✅                 | ❌              |
| Space optimized | ❌                 | ⭐              |
| Interview value | ⭐⭐⭐⭐              | ⭐⭐⭐⭐⭐          |

---

# 🔥 Most Important Connection

Don't think of Method 2 as a completely new problem.

Actually:

```text
Method 1:

Recursive Inorder
      ↓
prev vs current
      ↓
Find inversion
      ↓
Swap
```

Method 2:

```text
Morris Inorder
      ↓
previous vs current
      ↓
Find inversion
      ↓
Swap
```

### Only this changes:

```text
Traversal technique
```

The **core BST logic remains exactly the same**.

---

# 🧠 Morris Traversal — Golden Rule

Remember these 4 steps:

```text
1. Left nahi hai
      ↓
   Process current
      ↓
   Go right

2. Left hai
      ↓
   Find predecessor

3. Thread nahi hai
      ↓
   Create thread
      ↓
   Go left

4. Thread already hai
      ↓
   Remove thread
      ↓
   Process current
      ↓
   Go right
```
