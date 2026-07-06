# 📘 GFG: Boundary Traversal of Binary Tree

## 🔗 Question Link

**Link:** [GeeksforGeeks - Boundary Traversal of Binary Tree](https://www.geeksforgeeks.org/problems/boundary-traversal-of-binary-tree/1?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Print the **boundary nodes** of a binary tree in **anti-clockwise** direction.

Boundary consists of:

```text
1. Root
2. Left Boundary (excluding leaf nodes)
3. All Leaf Nodes (Left → Right)
4. Right Boundary (excluding leaf nodes, in reverse order)
```

---

# 🌳 Example

```text
              1
            /   \
           2     3
          / \   / \
         4   5 6   7
            / \
           8   9
```

Boundary Traversal

```text
Root           : 1

Left Boundary  : 2

Leaf Nodes     : 4 8 9 6 7

Right Boundary : 3 (Reverse)
```

Answer

```text
1 2 4 8 9 6 7 3
```

---

# 💡 Main Idea

Boundary traversal is divided into **4 independent parts**.

```text
Boundary Traversal

        Root
          │
          ▼
 Left Boundary
          │
          ▼
    Leaf Nodes
          │
          ▼
 Right Boundary (Reverse)
```

---

# 📌 Algorithm

### Step 1

Insert Root

```cpp
ans.push_back(root->data);
```


### Step 2

Traverse Left Boundary

Rules

* Skip leaf nodes
* Prefer left child
* If left doesn't exist, move right


### Step 3

Insert all Leaf Nodes

Traverse entire tree

Whenever

```cpp
left == NULL && right == NULL
```

Insert node.


### Step 4

Traverse Right Boundary

Rules

* Skip leaf nodes
* Prefer right child
* If right doesn't exist, move left
* Store in reverse order

---

#  Dry Run

Tree

```text
              1
            /   \
           2     3
          / \   / \
         4   5 6   7
            / \
           8   9
```


## Step 1

Insert Root

```text
ans

1
```


## Step 2

Left Boundary

Traversal

```text
2

↓

4 (Leaf)

Stop
```

Leaf isn't inserted here.

Result

```text
ans

1 2
```


## Step 3

Leaf Traversal

Visit tree left to right.

Leaf Nodes

```text
4

8

9

6

7
```

Result

```text
ans

1 2 4 8 9 6 7
```


## Step 4

Right Boundary

Traversal

```text
3

↓

7 (Leaf)

Stop
```

Insert while returning.

Result

```text
ans

1 2 4 8 9 6 7 3
```

Final Answer

```text
1 2 4 8 9 6 7 3
```

---

# 📌 Understanding Each Function

## 1️⃣ LeftSub()

Purpose

```text
Print Left Boundary
```

Rules

```text
Skip Leaf Nodes

Go Left First

If Left doesn't exist

Go Right
```

Example

```text
      1
     /
    2
   /
  3
 /
4
```

Output

```text
2 3
```

Leaf 4 is skipped.


## 2️⃣ leaf()

Purpose

```text
Print ALL Leaf Nodes
```

Condition

```cpp
if(!root->left && !root->right)
```

Example

```text
        1
      /   \
     2     3
    /
   4
```

Leaf

```text
4

3
```


## 3️⃣ RightSub()

Purpose

```text
Print Right Boundary
```

Rules

```text
Skip Leaf

Go Right First

Else Go Left

Insert while returning
```

Why?

Because answer should be

```text
Bottom → Up
```

Example

```text
      1
       \
        2
         \
          3
           \
            4
```

Traversal

```text
2

↓

3

↓

4 (Leaf)
```

Return

```text
3

↓

2
```

Answer

```text
3 2
```

---

# 🎯 Why Right Boundary is Reverse?

Question asks for

```text
Anti-clockwise Boundary
```

Example

```text
        1
      /   \
     2     3
          /
         5
```

Correct order

```text
1

2

5

3
```

Not

```text
1

2

3

5
```

Hence we insert while recursion returns.

```cpp
RightSub(root->right);

ans.push_back(root->data);
```

---

# ⏱️ Time Complexity

Left Boundary

```text
O(H)
```

Height of tree.



Leaf Traversal

```text
O(N)
```

Visits every node.



Right Boundary

```text
O(H)
```


## Overall

```text
O(N)
```

---

# 📦 Space Complexity

Recursive Stack

Worst Case

```text
O(N)
```

Balanced Tree

```text
O(log N)
```

Answer Vector

```text
O(N)
```



## Overall

```text
O(N)
```
