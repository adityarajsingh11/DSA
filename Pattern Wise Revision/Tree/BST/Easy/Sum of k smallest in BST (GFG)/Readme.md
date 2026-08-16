# 📝 GFG - Sum of K Smallest Elements in BST

### 🔗 GFG — Sum of K Smallest Elements in BST

[GFG — Sum of K Smallest Elements in BST](https://www.geeksforgeeks.org/problems/sum-of-k-smallest-elements-in-bst3029/1?utm_source=chatgpt.com)


---

# Problem Statement

Given the root of a **Binary Search Tree (BST)** and an integer `k`, find the **sum of the k smallest elements** in the BST.

### Example

```text
        5
       / \
      3   7
     / \
    2   4
```

If:

```text
k = 3
```

Inorder:

```text
2 → 3 → 4 → 5 → 7
```

The 3 smallest elements are:

```text
2, 3, 4
```

Therefore:

```text
sum = 2 + 3 + 4 = 9
```

---

# Main Observation

The most important BST property:

> **Inorder traversal of a BST gives elements in sorted order.**

```text
BST
 ↓
Inorder
 ↓
Sorted Order
```

Example:

```text
        5
       / \
      3   7
     / \
    2   4
```

Inorder:

```text
2 → 3 → 4 → 5 → 7
```

Therefore:

> **The first `k` nodes visited during inorder traversal are the `k` smallest elements.**

### 🧠 Memory Trick

> **“BST ka inorder sorted hota hai, so first K nodes ka sum = K smallest elements ka sum.”**

---

# Code

```cpp
void Ksum(Node* root, int& sum, int& K) {

    if(!root)
        return;

    // Left
    Ksum(root->left, sum, K);

    // Current
    K--;

    if(K >= 0)
        sum += root->data;

    // K smallest elements completed
    if(K <= 0)
        return;

    // Right
    Ksum(root->right, sum, K);
}

int sum(Node* root, int k) {

    int sum = 0;

    Ksum(root, sum, k);

    return sum;
}
```

---

# Why Inorder?

BST:

```text
        5
       / \
      3   7
     / \
    2   4
```

Inorder:

```text
Left → Root → Right
```

gives:

```text
2 → 3 → 4 → 5 → 7
```

This is already sorted.

Therefore:

```text
1st smallest = 2
2nd smallest = 3
3rd smallest = 4
...
```

So we don't need to sort the tree separately.

---

# Understanding `K`

This is the most important part of your code.

Initially:

```cpp
int k = 3;
```

We want:

```text
3 smallest nodes
```

Whenever we visit a node in inorder:

```cpp
K--;
```

means:

> **One smallest element has been processed.**

Example:

```text
K = 3
```

Visit first node:

```text
K = 2
```

Visit second:

```text
K = 1
```

Visit third:

```text
K = 0
```

Now 3 nodes have been processed.

---

# Why `K--` Before Adding?

Your code:

```cpp
K--;

if(K >= 0)
    sum += root->data;
```

Let's understand.

Suppose:

```text
K = 3
```

First node:

```text
K-- → 2
```

Then:

```text
2 >= 0
```

Add node.

Second:

```text
K-- → 1
```

Add.

Third:

```text
K-- → 0
```

Add.

So exactly **3 nodes** are added.

---

# Dry Run 

Consider:

```text
        5
       / \
      3   7
     / \
    2   4
```

And:

```text
K = 3
sum = 0
```

Inorder:

```text
2 → 3 → 4 → 5 → 7
```


### Step 1 — Node `2`

Initially:

```text
K = 3
sum = 0
```

Execute:

```cpp
K--;
```

Now:

```text
K = 2
```

Check:

```cpp
if(K >= 0)
```

Yes.

Add:

```text
sum = 0 + 2 = 2
```


### Step 2 — Node `3`

Before:

```text
K = 2
sum = 2
```

Decrease:

```text
K = 1
```

Add:

```text
sum = 2 + 3 = 5
```


### Step 3 — Node `4`

Before:

```text
K = 1
sum = 5
```

Decrease:

```text
K = 0
```

Add:

```text
sum = 5 + 4 = 9
```

Now:

```cpp
if(K <= 0)
    return;
```

Since:

```text
K = 0
```

we stop.

Final:

```text
sum = 9
```

---

# Dry Run Table

For:

```text
K = 3
```

| Current Node | K Before | `K--` | Add? | Sum |
| -----------: | -------: | ----: | ---- | --: |
|            2 |        3 |     2 | ✅    |   2 |
|            3 |        2 |     1 | ✅    |   5 |
|            4 |        1 |     0 | ✅    |   9 |

After node `4`:

```text
K = 0
```

So traversal stops.

### Answer:

```text
9
```

---

# Why `if(K <= 0) return`?

This is an **optimization**.

After finding `k` smallest elements, there is no need to visit the remaining nodes.

Example:

```text
Inorder:
2 3 4 5 7
```

If:

```text
K = 3
```

we only need:

```text
2 3 4
```

There is no reason to process:

```text
5 7
```

So:

```cpp
if(K <= 0)
    return;
```

stops the traversal.

---

# Important Point — Return Propagation

Notice:

```cpp
Ksum(root->left, sum, K);
```

After returning from the left subtree, `K` may already become `0`.

Your code then continues to current node.

For a normal valid `k` within the number of nodes, this works because the `K` reaches `0` exactly when the kth node is processed.

The important stopping condition is:

```cpp
if(K <= 0)
    return;
```

which prevents traversing the right subtree after the kth smallest element.

---

# Why `sum` Is Passed by Reference?

Function:

```cpp
void Ksum(Node* root, int& sum, int& K)
```

`sum` is passed by reference because recursive calls need to update the **same sum**.

Example:

```text
First node:
sum = 2

Second:
sum = 5

Third:
sum = 9
```

If `sum` were passed by value, every recursive call would get its own copy.

Using:

```cpp
int& sum
```

means:

> **All recursive calls update the same `sum`.**

---

# Why `K` Is Passed by Reference?

Same reason.

We want the count to be maintained across recursive calls:

```text
K = 3
 ↓
K = 2
 ↓
K = 1
 ↓
K = 0
```

Therefore:

```cpp
int& K
```

is required.

### 🧠 Remember

```text
sum → shared total
K   → shared count
```

Both need to be updated across recursion.

---

# Complete Flow

```text
                 BST
                  |
             Inorder
                  |
          ┌───────┴───────┐
          ↓               ↓
        LEFT            CURRENT
                          |
                        K--
                          |
                    Add to SUM
                          |
                    K == 0 ?
                    /       \
                  YES        NO
                   ↓          ↓
                 STOP        RIGHT
```

---

# Why We Don't Need Sorting?

You might think:

```text
Tree
 ↓
Store values
 ↓
Sort
 ↓
Take K smallest
```

But BST already gives sorted values through inorder.

So sorting is unnecessary.

### Without BST property:

```text
O(N log N)
```

for sorting.

### Using BST:

```text
Inorder → already sorted
```

So we can directly find the first `k`.

---

# 16. Complexity

Let:

* `N` = number of nodes
* `H` = height of tree

We visit nodes until the `k`th smallest element.

Worst case:

```text
O(N)
```

### Time

```text
O(N)
```

Worst case.

More precisely, we only process the nodes necessary to reach the kth smallest node, but asymptotically worst case is:

```text
O(N)
```

### Space

Because of recursion:

```text
O(H)
```

For balanced BST:

```text
O(log N)
```

For skewed BST:

```text
O(N)
```

### Final

```text
Time  = O(N)
Space = O(H)
```
