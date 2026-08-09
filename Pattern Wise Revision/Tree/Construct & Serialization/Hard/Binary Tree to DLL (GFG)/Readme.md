# 📝 Binary Tree to Doubly Linked List (GFG)

### 🔗 Question Links

**GFG:** [Binary Tree to DLL – GeeksforGeeks](https://www.geeksforgeeks.org/problems/binary-tree-to-dll/1?utm_source=chatgpt.com)


# Problem Statement

Given the root of a **Binary Tree**, convert it into a **Doubly Linked List (DLL)**.

The DLL should follow the **inorder traversal** of the binary tree.

### Inorder Traversal

```text
Left → Root → Right
```

---

# Example

Given:

```text
        1
       / \
      2   3
```

### Inorder

```text
2 → 1 → 3
```

Therefore, DLL:

```text
NULL ← 2 ⇄ 1 ⇄ 3 → NULL
```

### Output

Forward:

```text
2 1 3
```

Backward:

```text
3 1 2
```

---

# Why Inorder?

For the tree:

```text
        1
       / \
      2   3
```

Different traversals give:

```text
Preorder  → 1 2 3
Inorder   → 2 1 3
Postorder → 2 3 1
```

The problem requires:

```text
2 1 3
```

Therefore, we use:

```text
Inorder
```

---

# How Do We Convert It?

Normally, a binary tree node has:

```text
left  → left child
right → right child
```

In a DLL, we want:

```text
left  → previous node
right → next node
```

So during inorder traversal:

```text
Current node
     ↑
Previous node
```

We connect:

```cpp
prev->right = root;
root->left = prev;
```

This creates:

```text
prev ⇄ root
```

---

# Two Important Pointers

We maintain:

```cpp
Node* prev = NULL;
Node* head = NULL;
```

## `prev`

`prev` stores:

> The previous node visited during inorder traversal.

Example:

```text
Inorder:

2 → 1 → 3
```

When processing `1`:

```text
prev = 2
root = 1
```

When processing `3`:

```text
prev = 1
root = 3
```

## `head`

`head` stores:

> The first node of the DLL.

Since inorder starts with the leftmost node:

```text
2 → 1 → 3
↑
head
```

So:

```cpp
head = 2;
```

---

# Code

```cpp
class Solution {
public:

    Node* prev = NULL;
    Node* head = NULL;

    void inorder(Node* root) {

        if(root == NULL)
            return;

        // 1. Visit left subtree
        inorder(root->left);

        // 2. Process current node
        if(prev == NULL) {
            // First node in inorder
            head = root;
        }
        else {
            // Connect previous and current
            prev->right = root;
            root->left = prev;
        }

        // Current becomes previous
        prev = root;

        // 3. Visit right subtree
        inorder(root->right);
    }

    Node* bToDLL(Node* root) {

        inorder(root);

        return head;
    }
};
```

---

# Code Explanation

Let's understand each part carefully.


## Step 1: `prev` and `head`

```cpp
Node* prev = NULL;
Node* head = NULL;
```

Initially:

```text
prev = NULL
head = NULL
```

Why?

Because we haven't visited any node yet.


## Step 2: Start Inorder

```cpp
void inorder(TreeNode* root)
```

The traversal is:

```text
Left → Root → Right
```

So:

```cpp
inorder(root->left);
```

comes first.


## Step 3: Base Case

```cpp
if(root == NULL)
    return;
```

If there is no node, stop recursion.



## Step 4: Visit Left

```cpp
inorder(root->left);
```

For:

```text
        1
       / \
      2   3
```

we first go:

```text
1
↓
2
```

Then process `2`.


## Step 5: Identify First Node

```cpp
if(prev == NULL) {
    head = root;
}
```

The first node visited in inorder is the leftmost node.

For our tree:

```text
2
```

is the first node.

Initially:

```text
prev = NULL
```

Therefore:

```cpp
head = root;
```

So:

```text
head = 2
```


## Step 6: Connect Nodes

For every node after the first:

```cpp
else {
    prev->right = root;
    root->left = prev;
}
```

Suppose:

```text
prev = 2
root = 1
```

Then:

```cpp
prev->right = root;
```

means:

```text
2 → 1
```

And:

```cpp
root->left = prev;
```

means:

```text
2 ← 1
```

Together:

```text
2 ⇄ 1
```

## Step 7: Update `prev`

```cpp
prev = root;
```

This is extremely important.

After processing `1`:

```text
prev = 1
```

Why?

Because when we encounter the next node `3`, `1` will be its previous node.

---

# Dry Run

Consider:

```text
        1
       / \
      2   3
```

Initial:

```text
prev = NULL
head = NULL
```

## 🔵 Call 1

```cpp
inorder(1)
```

Go left:

```cpp
inorder(2)
```


## 🔵 Call 2

```cpp
inorder(2)
```

Go left:

```cpp
inorder(NULL)
```

Return.

Now process `2`.

Current:

```text
root = 2
prev = NULL
```

Condition:

```cpp
prev == NULL
```

is true.

Therefore:

```cpp
head = 2;
```

Now:

```text
head
 ↓
 2
```

Then:

```cpp
prev = root;
```

So:

```text
prev = 2
```


## 🔵 Process Right of 2

```cpp
inorder(2->right)
```

Right is `NULL`.

Return.

Now we go back to node `1`.



## 🔵 Process Node 1

Current:

```text
root = 1
prev = 2
```

`prev` is not NULL.

So:

```cpp
prev->right = root;
```

becomes:

```cpp
2->right = 1;
```

Now:

```text
2 → 1
```

Next:

```cpp
root->left = prev;
```

becomes:

```cpp
1->left = 2;
```

Now:

```text
2 ⇄ 1
```

Then:

```cpp
prev = root;
```

So:

```text
prev = 1
```


## 🔵 Process Right of 1

Now:

```cpp
inorder(1->right)
```

which means:

```cpp
inorder(3)
```


## 🔵 Process Node 3

Node `3` has no left child.

So we process it.

Current:

```text
root = 3
prev = 1
```

Connect:

```cpp
prev->right = root;
```

Therefore:

```text
1 → 3
```

Then:

```cpp
root->left = prev;
```

Therefore:

```text
1 ← 3
```

Together:

```text
2 ⇄ 1 ⇄ 3
```

Then:

```cpp
prev = root;
```

So:

```text
prev = 3
```



## Final DLL

```text
NULL ← 2 ⇄ 1 ⇄ 3 → NULL
```

### `head`

```text
head = 2
```

### Forward traversal

```text
2 → 1 → 3
```

### Backward traversal

```text
3 → 1 → 2
```

---

# The Most Important Three Lines

These are the **heart of the solution**:

```cpp
prev->right = root;
root->left = prev;
prev = root;
```

Suppose:

```text
prev = 1
root = 3
```

Then:

### Line 1

```cpp
prev->right = root;
```

```text
1 → 3
```

### Line 2

```cpp
root->left = prev;
```

```text
1 ← 3
```

Together:

```text
1 ⇄ 3
```

### Line 3

```cpp
prev = root;
```

Now:

```text
prev = 3
```

So the next node can be connected to `3`.

---

# Why `head` Is Needed

Suppose final DLL is:

```text
2 ⇄ 1 ⇄ 3
```

At the end:

```text
prev = 3
```

So `prev` points to the **last node**, not the first.

We need to return the first node:

```text
2
```

Therefore we save:

```cpp
head = 2;
```

at the beginning.

Finally:

```cpp
return head;
```

---

# Complexity

Let `N` be the number of nodes.

### Time

Every node is visited exactly once:

```text
O(N)
```

### Extra Space

Recursion stack:

```text
O(H)
```

where `H` = height of the tree.

For a balanced tree:

```text
O(log N)
```

For a skewed tree:

```text
O(N)
```
