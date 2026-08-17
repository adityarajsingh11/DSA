# 📝 GFG - Construct BST from Postorder

### 🔗 GFG — Construct BST from Postorder

[GFG — Construct BST from Postorder](https://www.geeksforgeeks.org/problems/construct-bst-from-post-order/1?utm_source=chatgpt.com)

---

# Problem Statement

Given the **postorder traversal** of a BST, construct the original Binary Search Tree and return its root.

### Postorder Traversal

```text
Left → Right → Root
```

Example:

```text
postorder = [1, 4, 3, 12, 10, 8]
```

The BST is:

```text
        8
       / \
      3   10
     / \   \
    1   4   12
```

Actually, note that this tree's postorder is `1, 4, 3, 12, 10, 8`; the key idea is that **the last element of a valid postorder traversal is always the root**.

---

# Main Observation

For **postorder**:

```text
Left → Right → Root
```

Therefore:

> **The last element is the root.**

Example:

```text
postorder = [1, 4, 3, 12, 10, 8]
                              ↑
                             ROOT
```

After taking the root, we move **backwards** through the array.

---

# Why Right First?

This is the most important part.

Suppose:

```text
        8
       / \
      3   10
```

Postorder is:

```text
Left → Right → Root
```

```text
3 → 10 → 8
```

If we start from the end:

```text
8 → 10 → 3
```

After root `8`, the next element `10` belongs to the **right subtree**.

Therefore, while traversing postorder **backwards**, the order becomes:

```text
Root → Right → Left
```

So your code correctly does:

```cpp
root->right = BST(...);
root->left = BST(...);
```

### Memory Trick

> **Postorder normally: Left → Right → Root**
> **Reverse postorder: Root → Right → Left**

---

# Code

```cpp
class Solution {
public:

    Node* BST(vector<int>& post,
              int& index,
              int lower,
              int upper) {

        // Invalid / no element
        if(index < 0 ||
           post[index] > upper ||
           post[index] < lower)
            return NULL;

        // Create root
        Node* root = new Node(post[index--]);

        // Right subtree
        root->right = BST(post,
                          index,
                          root->data,
                          upper);

        // Left subtree
        root->left = BST(post,
                         index,
                         lower,
                         root->data);

        return root;
    }

    Node* constructTree(vector<int>& post) {

        int index = post.size() - 1;

        return BST(post, index, INT_MIN, INT_MAX);
    }
};
```

---

# Understanding `index`

```cpp
int index = post.size() - 1;
```

Why last index?

Because in postorder:

```text
Left → Right → Root
```

the **root is at the end**.

Example:

```text
Index:     0  1  2  3  4  5
Postorder: 1  4  3  7 10  8
                              ↑
                            Root
```

So:

```text
index = 5
```

---

# Why `index--`?

You create the current root:

```cpp
Node* root = new Node(post[index--]);
```

Suppose:

```text
index = 5
post[5] = 8
```

Create:

```text
root = 8
```

Then:

```text
index--
```

so:

```text
index = 4
```

Now we process:

```text
post[4] = 10
```

This moves **backwards** through postorder.

---

# Understanding `lower` and `upper`

These define the valid range for the current subtree.

Initially:

```text
lower = INT_MIN
upper = INT_MAX
```

So root can be anything.

For:

```text
        8
       / \
      3   10
```

### Left subtree of 8

```text
(lower, 8)
```

### Right subtree of 8

```text
(8, upper)
```

Because:

```text
Left < Root < Right
```

---

# Base Condition

```cpp
if(index < 0 ||
   post[index] > upper ||
   post[index] < lower)
    return NULL;
```

There are three cases.

### Case 1 — Array finished

```cpp
index < 0
```

No elements left.

Return:

```cpp
NULL
```

### Case 2 — Value too large

```cpp
post[index] > upper
```

Current value cannot belong to this subtree.

Return:

```cpp
NULL
```

### Case 3 — Value too small

```cpp
post[index] < lower
```

Again, current value doesn't belong here.

Return:

```cpp
NULL
```

### Important

When the value is outside the range:

> **Don't decrement `index`.**

Because that element may belong to another subtree.

---

# Creating the Root

```cpp
Node* root = new Node(post[index--]);
```

The current element becomes the root of this subtree.

Because we're processing **reverse postorder**:

```text
Root → Right → Left
```

---

# Why Right Subtree First?

```cpp
root->right = BST(post,
                  index,
                  root->data,
                  upper);
```

For root `8`:

```text
Right range:

(8, +∞)
```

The next element in reverse postorder is likely the largest/right-subtree element.

Example:

```text
postorder:
1 4 3 7 10 8
              ↑
              8 root

Move backwards:

8 → 10 → 7 → 3 → ...
```

After `8`, `10` belongs to its right subtree.

So:

```text
Right first
```

---

# Why Left Subtree Second?

```cpp
root->left = BST(post,
                 index,
                 lower,
                 root->data);
```

For root `8`:

```text
Left range:

(-∞, 8)
```

After all valid right-subtree elements are consumed, the remaining values belong to the left subtree.

---

# Dry Run 

Let's use a correct postorder:

```text
postorder = [1, 4, 3, 7, 10, 8]
```

This represents:

```text
        8
       / \
      3   10
     / \    \
    1   4    7
```

Wait — this tree is **not** a valid BST because `7` cannot be the right child of `10`.

So let's use a correct BST:

```text
        8
       / \
      3   10
     / \    \
    1   5    12
```

Its postorder is:

```text
[1, 5, 3, 12, 10, 8]
```

We'll dry-run this.


## Step 1 — Root `8`

Initially:

```text
index = 5
lower = INT_MIN
upper = INT_MAX
```

Current:

```text
post[5] = 8
```

Create:

```text
root = 8
```

Then:

```text
index = 4
```

Tree:

```text
        8
```


## Build Right of 8

Range:

```text
(8, INT_MAX)
```

Current:

```text
post[4] = 10
```

Check:

```text
8 < 10 < INT_MAX
```

✅

Create:

```text
        8
         \
          10
```

Then:

```text
index = 3
```


## Right of 10

Range:

```text
(10, INT_MAX)
```

Current:

```text
post[3] = 12
```

Check:

```text
10 < 12 < INT_MAX
```

✅

Create:

```text
        8
         \
          10
            \
             12
```

Then:

```text
index = 2
```

## Right of 12

Range:

```text
(12, INT_MAX)
```

Current:

```text
post[2] = 3
```

Check:

```text
3 < 12
```

❌

So:

```text
right of 12 = NULL
```

Important:

```text
index remains 2
```

because `3` may belong to another subtree.


## Left of 12

Range:

```text
(10, 12)
```

Current:

```text
post[2] = 3
```

Again:

```text
3 < 10
```

❌

So:

```text
left of 12 = NULL
```

Return to node `10`.


## Left of 10

Range:

```text
(8, 10)
```

Current:

```text
post[2] = 3
```

Again:

```text
3 < 8
```

❌

So:

```text
left of 10 = NULL
```

Now return to root `8`.



## Left of 8

Range:

```text
(INT_MIN, 8)
```

Current:

```text
post[2] = 3
```

Check:

```text
INT_MIN < 3 < 8
```

✅

Create:

```text
        8
       /
      3
```

Then:

```text
index = 1
```

## Right of 3

Range:

```text
(3, 8)
```

Current:

```text
post[1] = 5
```

Check:

```text
3 < 5 < 8
```

✅

Create:

```text
        8
       /
      3
       \
        5
```

Then:

```text
index = 0
```

## Left of 5

Range:

```text
(3, 5)
```

Current:

```text
post[0] = 1
```

Check:

```text
1 < 3
```

❌

Return `NULL`.


## Left of 3

Range:

```text
(INT_MIN, 3)
```

Current:

```text
post[0] = 1
```

Check:

```text
INT_MIN < 1 < 3
```

✅

Create:

```text
        8
       /
      3
     / \
    1   5
```

Then:

```text
index = -1
```

Done.

Final tree:

```text
        8
       / \
      3   10
     / \    \
    1   5    12
```

---

# Dry Run Table

| Index | Value | Range     | Action      |
| ----: | ----: | --------- | ----------- |
|     5 |     8 | `(-∞,+∞)` | Root        |
|     4 |    10 | `(8,+∞)`  | Right of 8  |
|     3 |    12 | `(10,+∞)` | Right of 10 |
|     2 |     3 | `(12,+∞)` | ❌ NULL      |
|     2 |     3 | `(10,12)` | ❌ NULL      |
|     2 |     3 | `(8,10)`  | ❌ NULL      |
|     2 |     3 | `(-∞,8)`  | Left of 8   |
|     1 |     5 | `(3,8)`   | Right of 3  |
|     0 |     1 | `(3,5)`   | ❌ NULL      |
|     0 |     1 | `(-∞,3)`  | Left of 3   |

---

# The Most Important Difference From Preorder

You previously solved:

### Preorder → BST

Preorder:

```text
Root → Left → Right
```

So:

```cpp
root->left = ...
root->right = ...
```

### Postorder → BST

Postorder:

```text
Left → Right → Root
```

When processing backwards:

```text
Root → Right → Left
```

So:

```cpp
root->right = ...
root->left = ...
```

### Remember

```text
Preorder:
First element = Root
Left first

Postorder:
Last element = Root
Right first (when traversing backwards)
```

---

# 25. Preorder vs Postorder

| Feature            | Preorder            | Postorder           |
| ------------------ | ------------------- | ------------------- |
| Original traversal | Root → Left → Right | Left → Right → Root |
| Root               | First element       | Last element        |
| Starting index     | `0`                 | `N-1`               |
| Movement           | `index++`           | `index--`           |
| Processing         | Left first          | Right first         |
| Pattern            | Bounds              | Bounds              |

### Easy Trick

> **Preorder → start from beginning → Left first**
> **Postorder → start from end → Right first**

---

# Why Bounds Are Necessary

Consider:

```text
        8
       /
      3
       \
        7
```

`7` is valid because:

```text
3 < 7 < 8
```

So when building the right subtree of `3`, its range is:

```text
(3, 8)
```

Not:

```text
(3, +∞)
```

The upper bound `8` comes from the ancestor.

This ensures every node satisfies the BST property with respect to **all ancestors**.

---

# Complexity

Let:

* `N` = number of nodes
* `H` = height of the BST

### Time

Every preorder/postorder element is processed at most once:

```text
O(N)
```

### Space

Only recursion stack:

```text
O(H)
```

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
