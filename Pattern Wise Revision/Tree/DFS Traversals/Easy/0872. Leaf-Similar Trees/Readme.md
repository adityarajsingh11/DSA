# 📝 LeetCode 872 – Leaf-Similar Trees

**Problem Link:**
[LeetCode 872 – Leaf-Similar Trees](https://leetcode.com/problems/leaf-similar-trees/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given the roots of **two binary trees**.

Return

```text
true
```

if both trees have the **same leaf sequence**.

Otherwise return

```text
false
```

---

# ❓ What is a Leaf Node?

A node is called a **Leaf Node** if

```text
Left == NULL

AND

Right == NULL
```

Example

```text
      1
     / \
    2   3
   /
  4
```

Leaf Nodes

```text
4

3
```

Leaf Sequence

```text
[4,3]
```

---

# Example 1

Tree 1

```text
        3
       / \
      5   1
     / \
    6   2
       / \
      7   4
```

Leaf Sequence

```text
[6,7,4,1]
```

Tree 2

```text
          3
        /   \
       5     1
      /     /
     6     7
          / \
         4   2
              \
               1
```

Leaf Sequence

```text
[6,7,4,1]
```

Output

```text
true
```

---

# 💡 Key Observation

The question does **not** ask whether the two trees are identical.

It only asks

```text
Are the Leaf Nodes

(from Left → Right)

same?
```

We don't care about

```text
Root

Internal Nodes

Tree Shape
```

Only the **leaf sequence** matters.

---

#  Intuition

Traverse both trees.

Whenever you reach a leaf,

store its value in a vector.

Finally compare

```cpp
vector1 == vector2
```

If equal

```text
true
```

Else

```text
false
```

---

# Visualization

Tree

```text
        1
      /   \
     2     3
    / \
   4   5
```

DFS Traversal

```text
1

↓

2

↓

4

Leaf

↓

Store 4

↓

Back

↓

5

Leaf

↓

Store 5

↓

Back

↓

3

Leaf

↓

Store 3
```

Leaf Sequence

```text
[4,5,3]
```

---

# How to Identify a Leaf?

Condition

```cpp
root->left == NULL &&
root->right == NULL
```

Then

```cpp
leaf.push_back(root->val);
```

---

# Recursive Idea

Create a function

```cpp
dfs(root, leaf)
```

Steps

```text
If root is NULL

↓

Return

↓

If root is Leaf

↓

Store Value

↓

Return

↓

Visit Left

↓

Visit Right
```

---

# Algorithm

```text
Create vector1

↓

DFS(Tree1)

↓

Store Leaf Nodes

↓

Create vector2

↓

DFS(Tree2)

↓

Store Leaf Nodes

↓

Compare Both Vectors

↓

Return Result
```

---

# Dry Run

## Tree 1

```text
      1
     / \
    2   3
   / \
  4   5
```

Initially

```text
leaf = []
```

Visit

```text
1
```

↓

Visit

```text
2
```

↓

Visit

```text
4
```

Leaf

```text
leaf = [4]
```

↓

Back

↓

Visit

```text
5
```

Leaf

```text
leaf = [4,5]
```

↓

Back

↓

Visit

```text
3
```

Leaf

```text
leaf = [4,5,3]
```

## Tree 2

Suppose DFS also gives

```text
[4,5,3]
```

Compare

```cpp
leaf1 == leaf2
```

Return

```text
true
```


---

# Why DFS?

DFS naturally visits nodes in

```text
Root

↓

Left

↓

Right
```

Since we store only leaf nodes,

the vector automatically contains leaf values in **left-to-right order**.

---

# Why Use a Vector?

Suppose

Tree 1

```text
Leaf Sequence

[6,7,4,1]
```

Tree 2

```text
Leaf Sequence

[6,7,4,1]
```

Vectors can be directly compared.

```cpp
leaf1 == leaf2
```

returns

```text
true
```

No need to compare each element manually.

---

# Complexity

Let

```text
N = Nodes in Tree1

M = Nodes in Tree2
```

DFS visits every node once.

```text
Time : O(N + M)
```

Extra Space

```text
Leaf Vectors

+

Recursion Stack
```

Overall

```text
Space : O(N + M)
```
