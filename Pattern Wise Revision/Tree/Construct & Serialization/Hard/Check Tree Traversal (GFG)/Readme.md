# GFG - Check if Preorder, Inorder and Postorder are of Same Tree

**Question Link:**
[https://www.geeksforgeeks.org/problems/check-if-preorder-inorder-and-postorder-traversals-are-of-same-tree/1](https://www.geeksforgeeks.org/problems/check-if-preorder-inorder-and-postorder-traversals-are-of-same-tree/1)

---

# Problem Summary

You are given three traversals of a binary tree:

* **Preorder**
* **Inorder**
* **Postorder**

Your task is to check whether these three traversals belong to the **same binary tree**.

Return:

```text
true  -> If all traversals belong to the same tree

false -> Otherwise
```

---

# Key Idea

We cannot directly compare the three arrays.

Instead,

```text
Preorder + Inorder

       ↓

Construct Binary Tree

       ↓

Generate Postorder

       ↓

Compare with Given Postorder
```

If both postorders are same,

Return

```text
true
```

Otherwise

```text
false
```

---

# Important Concepts

### Preorder

```text
Root

↓

Left

↓

Right
```

The first unused element is always the **Root**.


### Inorder

```text
Left

↓

Root

↓

Right
```

The root divides the tree into

```text
Left Subtree

and

Right Subtree
```

### Postorder

```text
Left

↓

Right

↓

Root
```

---

# Complete Flow

```text
Preorder + Inorder

        │
        ▼
Build Binary Tree

        │
        ▼
Generate Postorder

        │
        ▼
Compare with Given Postorder

        │
        ▼
Return Answer
```

---

# Function 1 : findindex()

```cpp
int findindex(...)
```

## Purpose

Find the position of the root inside the inorder array.

Example

```text
Inorder

4 2 5 1 3
```

Root

```text
1
```

Position

```text
4 2 5 1 3
      ↑
```

Return

```text
3
```

### Why?

Because inorder follows

```text
Left

Root

Right
```

Everything before root

↓

Left Subtree

Everything after root

↓

Right Subtree

---

# Function 2 : Tree()

This function constructs the binary tree recursively.



## Step 1

Create root using preorder.

```cpp
Node* root = new Node(preorder[index]);
```

Why?

Because

```text
Preorder

Root

Left

Right
```

The current preorder element is always the root.


## Step 2

Find root in inorder.

```cpp
findindex(...)
```

This tells where to split the tree.


## Step 3

Increase preorder index.

```cpp
index++;
```

Next preorder element becomes the next root.


## Step 4

Build Left Subtree

```cpp
root->left = Tree(...)
```

## Step 5

Build Right Subtree

```cpp
root->right = Tree(...)
```

---

# Function 3 : post()

Generate postorder traversal.

Traversal order

```text
Left

↓

Right

↓

Root
```

Store nodes inside a vector.

---

# Function 4 : checktree()

Main function.

Steps

```text
Build Tree

↓

Generate Postorder

↓

Compare with Given Postorder

↓

Return true / false
```

---

# Dry Run

## Input

```text
Preorder

1 2 4 5 3
```

```text
Inorder

4 2 5 1 3
```

```text
Postorder

4 5 2 3 1
```


## First Recursive Call

Current preorder index

```text
0
```

Root

```text
1
```

Tree

```text
1
```

Find root in inorder

```text
4 2 5 1 3
      ↑
```

Split

Left

```text
4 2 5
```

Right

```text
3
```



## Second Recursive Call

Current preorder index

```text
1
```

Root

```text
2
```

Tree

```text
    1
   /
  2
```

Split

Left

```text
4
```

Right

```text
5
```


## Third Recursive Call

Current preorder index

```text
2
```

Root

```text
4
```

Tree

```text
    1
   /
  2
 /
4
```

No children.

Return.

## Fourth Recursive Call

Current preorder index

```text
3
```

Root

```text
5
```

Tree

```text
    1
   /
  2
 / \
4   5
```

Return.


## Fifth Recursive Call

Current preorder index

```text
4
```

Root

```text
3
```

Final Tree

```text
      1
     / \
    2   3
   / \
  4   5
```



# Generate Postorder

Traversal

```text
Left

↓

Right

↓

Root
```

Visit order

```text
4

↓

5

↓

2

↓

3

↓

1
```

Generated vector

```text
4 5 2 3 1
```


# Compare

Generated

```text
4 5 2 3 1
```

Given

```text
4 5 2 3 1
```

Same

↓

Return

```text
true
```

---

# Visualization

```text
Preorder

1 2 4 5 3
│
│ Root = 1
▼

Inorder

4 2 5 |1| 3

Left = 4 2 5

Right = 3

↓

Build Left

↓

Build Right

↓

Final Tree

      1
     / \
    2   3
   / \
  4   5

↓

Generate Postorder

4 5 2 3 1

↓

Compare
```

---

# Time Complexity

Current solution

Finding root in inorder

```text
O(N)
```

This happens for every node.

Overall

```text
O(N²)
```

Generating Postorder

```text
O(N)
```

Comparing

```text
O(N)
```

Final

```text
O(N²)
```


## Optimization

Instead of searching every time,

store

```cpp
unordered_map<int,int> mp;
```

```text
Value

↓

Index in Inorder
```

Then

```text
Searching Root

O(1)
```

Overall complexity becomes

```text
O(N)
```

---

# Space Complexity

Recursive Stack

```text
O(H)
```

Worst Case

```text
O(N)
```

Postorder Vector

```text
O(N)
```

Overall

```text
O(N)
```
