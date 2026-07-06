# 📘 Diagonal Traversal of Binary Tree (GFG)

**Link:** [GeeksforGeeks - Diagonal Traversal of Binary Tree](https://www.geeksforgeeks.org/problems/diagonal-traversal-of-binary-tree/1?utm_source=chatgpt.com)

---
# 📝 Problem Summary

Given a binary tree, print the nodes **diagonal by diagonal**.

### Rule

```text
Right Child → Same Diagonal
Left Child  → Next Diagonal
```

Example

```text
            8
          /   \
         3     10
        / \      \
       1   6      14
          / \     /
         4   7   13
```

Output

```text
8 10 14 3 6 7 13 1 4
```
---

# 💡 Core Idea

Assign every node a **diagonal number**.

### Rules

* Root → Diagonal **0**
* Left Child → **Diagonal + 1**
* Right Child → **Same Diagonal**

```text
Right Move  -> Same Diagonal
Left Move   -> Next Diagonal
```

---

# Example

```text
            8
          /   \
         3     10
        / \      \
       1   6      14
          / \     /
         4   7   13
```

Assign diagonal numbers:

```text
            8(0)
          /      \
      3(1)       10(0)
      /   \          \
   1(2)  6(1)       14(0)
         /  \        /
      4(2) 7(1)   13(1)
```

Grouping:

```text
Diagonal 0 : 8 10 14

Diagonal 1 : 3 6 7 13

Diagonal 2 : 1 4
```

Final Answer:

```text
8 10 14 3 6 7 13 1 4
```

---

# Algorithm

### Step 1

Find the maximum diagonal.

```cpp
find(root,0,l);
```

Rule:

```text
Left  -> pos + 1
Right -> pos
```

### Step 2

Create the answer array.

```cpp
vector<vector<int>> ans(l+1);
```


### Step 3

Store every node in its diagonal.

```cpp
ans[pos].push_back(root->data);
```


### Step 4

Convert the 2D vector into a 1D vector.

---

# Dry Run

## First DFS (Finding Maximum Diagonal)

```
find(8,0)

l = 0

Left -> 3(1)
l = 1

Left -> 1(2)
l = 2

Back

Right -> 6(1)

Left -> 4(2)

Right -> 7(1)

Back

Right -> 10(0)

Right -> 14(0)

Left -> 13(1)
```

Maximum diagonal:

```text
l = 2
```



## Second DFS (Store Nodes)

Initially

```text
ans[0] = {}

ans[1] = {}

ans[2] = {}
```

Visit 8

```text
ans[0] = {8}
```

Visit 3

```text
ans[1] = {3}
```

Visit 1

```text
ans[2] = {1}
```

Visit 6

```text
ans[1] = {3,6}
```

Visit 4

```text
ans[2] = {1,4}
```

Visit 7

```text
ans[1] = {3,6,7}
```

Visit 10

```text
ans[0] = {8,10}
```

Visit 14

```text
ans[0] = {8,10,14}
```

Visit 13

```text
ans[1] = {3,6,7,13}
```

Final:

```text
ans[0] = {8,10,14}

ans[1] = {3,6,7,13}

ans[2] = {1,4}
```



## Convert into 1D

```
temp = {}

Add ans[0]
→ 8 10 14

Add ans[1]
→ 8 10 14 3 6 7 13

Add ans[2]
→ 8 10 14 3 6 7 13 1 4
```

Final Output:

```text
8 10 14 3 6 7 13 1 4
```

---

# 🎯 Why Left = pos + 1 ?

Suppose we are at node

```
8
```

Move Right

```
8
 \
 10
```

Still on the same diagonal.

```
Diagonal = 0
```

Now move Left

```
8
/
3
```

We crossed into the next diagonal.

```
Diagonal = 1
```

Hence

```cpp
Left  → pos+1

Right → pos
```

---

# ⏱️ Time Complexity

### First DFS

```
O(N)
```

Visits every node once.


### Second DFS

```
O(N)
```

Again visits every node once.


### Flatten 2D Vector

```
O(N)
```

Total nodes copied = N.


## Overall Time Complexity

```
O(N)
```

---

# 📦 Space Complexity

### Recursive Stack

Worst case

```
O(H)
```

where **H = height of tree**

Worst case skew tree

```
O(N)
```

Balanced tree

```
O(log N)
```


### 2D Vector

Stores all nodes

```
O(N)
```


## Overall Space Complexity

```
O(N)
```

