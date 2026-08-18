# 📝 GFG - BST Keys in a Range

### 🔗 GFG — BST Keys in a Range

[GFG — BST Keys in a Range](https://www.geeksforgeeks.org/problems/bst-keys-in-a-range/1?utm_source=chatgpt.com)

---

# Problem Statement

Given a **BST**, two values `low` and `high` are given. Find all nodes whose values lie in the range:

```text
low ≤ node->data ≤ high
```

The answer should be returned in **sorted order**.

### Example

```text
        10
       /  \
      5    15
     / \     \
    3   7     20
```

```text
low = 5
high = 15
```

Valid nodes:

```text
5 7 10 15
```

Because:

```text
5 ≤ value ≤ 15
```

---

# Main BST Observation

BST property:

```text
Left < Root < Right
```

This allows us to **skip unnecessary subtrees**.

There are 3 cases.

## Case 1 — `root->data < low`

```text
root->data < low
```

Current node is too small.

Since everything in the **left subtree is even smaller**:

```text
        root
       /
    smaller
```

Left subtree cannot contain a valid answer.

So:

```cpp
find(root->right, ans, low, high);
```

### Trick

> **Root too small → skip LEFT → go RIGHT**


## Case 2 — `root->data > high`

Current node is too large.

Everything in its right subtree will be even larger:

```text
        root
           \
          bigger
```

So right subtree cannot contain a valid answer.

Therefore:

```cpp
find(root->left, ans, low, high);
```

###  Trick

> **Root too large → skip RIGHT → go LEFT**

## Case 3 — Root Is Inside Range

If:

```text
low ≤ root->data ≤ high
```

Then current node is valid.

But we also need all valid nodes from both sides.

So use **inorder traversal**:

```text
Left → Root → Right
```

```cpp
find(root->left, ans, low, high);

ans.push_back(root->data);

find(root->right, ans, low, high);
```

Because BST inorder gives values in **sorted order**.

---

# Your Code

```cpp
class Solution {
public:

    void find(Node* root, vector<int>& ans,
              int low, int high) {

        // Base case
        if(root == NULL)
            return;

        // Root is too small
        if(root->data < low) {
            find(root->right, ans, low, high);
        }

        // Root is too large
        else if(root->data > high) {
            find(root->left, ans, low, high);
        }

        // Root lies inside range
        else {

            // Left
            find(root->left, ans, low, high);

            // Current
            ans.push_back(root->data);

            // Right
            find(root->right, ans, low, high);
        }
    }

    vector<int> nodesInRange(Node* root, int low, int high) {

        vector<int> ans;

        find(root, ans, low, high);

        return ans;
    }
};
```

---

# Proper Dry Run

Consider:

```text
             10
            /  \
           5    15
          / \   / \
         3   7 12  20
```

Given:

```text
low = 5
high = 15
```

We need:

```text
5 7 10 12 15
```

## Step 1 — Root = 10

Check:

```text
5 ≤ 10 ≤ 15
```

✅ `10` is inside the range.

So we need:

```text
LEFT → 10 → RIGHT
```


## Step 2 — Go Left → Node 5

```text
5 ≤ 5 ≤ 15
```

✅ Valid.

Again:

```text
LEFT → 5 → RIGHT
```

## Step 3 — Node 3

```text
3 < 5
```

So `3` is too small.

Because its left subtree contains values even smaller:

```text
       3
      /
   smaller
```

We **skip left** and go right.

Here there is no right child:

```text
NULL
```

Return.

## Step 4 — Add 5

Now:

```cpp
ans.push_back(5);
```

Answer:

```text
[5]
```


## Step 5 — Node 7

`7` is within:

```text
5 ≤ 7 ≤ 15
```

So add:

```text
[5, 7]
```

## Step 6 — Return to 10

Now add:

```text
10
```

Answer:

```text
[5, 7, 10]
```


## Step 7 — Go Right → Node 15

```text
5 ≤ 15 ≤ 15
```

✅ Valid.

Go left first.


## Step 8 — Node 12

```text
5 ≤ 12 ≤ 15
```

✅ Add:

```text
[5, 7, 10, 12]
```

Then return to `15`.


## Step 9 — Add 15

```text
[5, 7, 10, 12, 15]
```


## Step 10 — Node 20

```text
20 > 15
```

Too large.

Its right subtree will be even larger, so:

```text
SKIP RIGHT
```

Only search left.

No more valid nodes.

### Final Answer

```text
[5, 7, 10, 12, 15]
```

---

# Dry Run Table

| Node | Condition    | Action              |
| ---: | ------------ | ------------------- |
|   10 | Inside range | Left → Add → Right  |
|    5 | Inside range | Left → Add → Right  |
|    3 | `< low`      | Skip left, go right |
|    7 | Inside range | Add                 |
|   15 | Inside range | Left → Add → Right  |
|   12 | Inside range | Add                 |
|   20 | `> high`     | Skip right, go left |

Final:

```text
5 → 7 → 10 → 12 → 15
```

---

# Why Inorder?

When the current node is inside the range, we do:

```cpp
find(left);
ans.push_back(root->data);
find(right);
```

This is **inorder traversal**:

```text
Left → Root → Right
```

For a BST, inorder always produces sorted order.

Example:

```text
BST:
       10
      /  \
     5    15

Inorder:
5 → 10 → 15
```

Therefore the answer automatically comes in sorted order.

---

# Why We Can Skip Subtrees?

This is the most important concept of this question.

### If:

```text
root->data < low
```

Example:

```text
low = 5

       3
      / \
     1   4
```

All values on the left are:

```text
≤ 3
```

So they definitely cannot be `≥ 5`.

Therefore:

```text
❌ Skip LEFT
✅ Search RIGHT
```


### If:

```text
root->data > high
```

Example:

```text
high = 15

       20
      /  \
    17    25
```

Everything on the right is:

```text
≥ 20
```

So nothing can be `≤ 15`.

Therefore:

```text
❌ Skip RIGHT
✅ Search LEFT
```

---

# Pattern

### **BST Range Search + Pruning + Inorder**

Remember:

```text
root < low
    ↓
Skip LEFT
Go RIGHT
```

```text
root > high
    ↓
Skip RIGHT
Go LEFT
```

```text
low ≤ root ≤ high
    ↓
LEFT → ROOT → RIGHT
```

### Easy Trick

> **Too Small → Right**
> **Too Large → Left**
> **Inside → Inorder**

---

# Complexity

Let:

* `N` = total nodes
* `K` = number of nodes in the answer
* `H` = height of BST

Because we prune subtrees that cannot contain valid values, we don't necessarily visit every node.

A common bound for this range-search traversal is:

```text
O(H + K)
```

for the relevant search paths and reported nodes, with the exact behavior depending on the tree shape.

In the worst case, we may visit all nodes:

```text
Time = O(N)
```

### Space

Recursion stack:

```text
O(H)
```

And the output itself requires:

```text
O(K)
```

So:

```text
Auxiliary Space = O(H)
Output Space     = O(K)
```
