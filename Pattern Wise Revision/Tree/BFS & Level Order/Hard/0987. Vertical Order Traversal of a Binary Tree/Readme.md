# LeetCode 987 - Vertical Order Traversal of a Binary Tree

**Question Link:**
[https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

---

# Problem Summary

You are given the **root of a binary tree**.

Return the **Vertical Order Traversal** of the tree.

Each node has:

* **Row**
* **Column**

Rules:

1. Print columns from **left to right**.
2. Inside a column, print nodes from **top to bottom**.
3. If two nodes have the **same row and same column**, print the **smaller value first**.

---

# Example

```text
        3
       / \
      9   20
         /  \
        15   7
```

Coordinates

| Node | Row | Column |
| ---- | --: | -----: |
| 3    |   0 |      0 |
| 9    |   1 |     -1 |
| 20   |   1 |      1 |
| 15   |   2 |      0 |
| 7    |   2 |      2 |

Output

```text
[
 [9],
 [3,15],
 [20],
 [7]
]
```

---

# Important Rule

Suppose

```text
        1
       / \
      2   3
       \ /
        5 4
```

Coordinates

| Node | Row | Column |
| ---- | --: | -----: |
| 1    |   0 |      0 |
| 2    |   1 |     -1 |
| 3    |   1 |      1 |
| 5    |   2 |      0 |
| 4    |   2 |      0 |

Notice

```text
5

and

4
```

Both are at

```text
Row = 2

Column = 0
```

Output should be

```text
[1,4,5]
```

NOT

```text
[1,5,4]
```

Because when

```text
Same Row

Same Column
```

↓

Sort by

```text
Node Value
```

---

# Pattern

```text
Binary Tree
        │
        ▼
Horizontal Distance (Column)
        │
        ▼
Level Order Traversal (BFS)
        │
        ▼
Store (Column + Row)
        │
        ▼
Sort Same Row & Column
        │
        ▼
Vertical Traversal
```

---

# Key Idea

Every node has two coordinates.

```text
Root

Row = 0

Column = 0
```

Move Left

```text
Row + 1

Column - 1
```

Move Right

```text
Row + 1

Column + 1
```

Example

```text
            1(0,0)
          /         \
     2(1,-1)      3(1,1)
        \          /
      5(2,0)    4(2,0)
```

---

# Complete Algorithm

```text
Step 1

Find Leftmost & Rightmost Column

        ↓

Step 2

Create Positive & Negative 3D Arrays

        ↓

Step 3

Perform BFS

        ↓

Step 4

Store Node by (Column, Row)

        ↓

Step 5

Sort Every (Row, Column)

        ↓

Step 6

Merge Columns

        ↓

Return Answer
```

---

# Step 1 : Find Column Range

Use DFS.

Purpose

```cpp
find(root,0,l,r);
```

Find

```text
Minimum Column

Maximum Column
```

Example

```text
        1
      /   \
     2     3
    /
   4
```

Columns

```text
4 -> -2

2 -> -1

1 -> 0

3 -> +1
```

Result

```text
l = -2

r = 1
```

## Why Find l and r?

Because vectors cannot have negative index.

We need

```text
Positive Columns

Negative Columns
```

before creating arrays.


# Step 2 : Create 3D Arrays

Positive

```cpp
vector<vector<vector<int>>> positive;
```

Negative

```cpp
vector<vector<vector<int>>> negative;
```



## Why 3D?

We need to store

```text
Column
      │
      ▼
Row
      │
      ▼
Values
```

Example

```text
positive

Column 0

↓

Row0

↓

[1]
```

```text
↓

Row1

↓

[]
```

```text
↓

Row2

↓

[5,4]
```

This cannot be stored in a 2D vector.


# Step 3 : BFS

Queues

```cpp
queue<TreeNode*> q;

queue<pair<int,int>> info;
```

`pair`

```text
first

↓

Row
```

```text
second

↓

Column
```

Initially

```text
Node = Root

Row = 0

Column = 0
```

---

# Step 4 : Store Nodes

If

```cpp
column >= 0
```

Store

```cpp
positive[column][row]
```

Else

```cpp
negative[abs(column)][row]
```

Example

```text
Column 0

↓

Row2

↓

5

4
```


# Step 5 : Sort

Suppose

```text
Row2

↓

5

4
```

Sort

```cpp
sort(...)
```

Result

```text
4

5
```

Why?

Because LeetCode says

```text
Same Row

Same Column

↓

Smaller Value First
```


# Step 6 : Merge Columns

Negative

Traverse

```text
-3

↓

-2

↓

-1
```

Positive

Traverse

```text
0

↓

1

↓

2
```

Return answer.

---

# Dry Run

Input

```text
        1
       / \
      2   3
       \ /
        5 4
```



## Step 1

Find Columns

```text
l = -1

r = 1
```



## Step 2

Initially

```text
Positive

0 -> []

1 -> []
```

```text
Negative

0 -> []

1 -> []
```


## Step 3

#### Visit Root

```text
Node = 1

Row = 0

Column = 0
```

Store

```text
positive[0][0]

↓

1
```


#### Visit 2

```text
Row = 1

Column = -1
```

Store

```text
negative[1][1]

↓

2
```



#### Visit 3

```text
Row = 1

Column = 1
```

Store

```text
positive[1][1]

↓

3
```



#### Visit 5

```text
Row = 2

Column = 0
```

Store

```text
positive[0][2]

↓

5
```


#### Visit 4

```text
Row = 2

Column = 0
```

Store

```text
positive[0][2]

↓

5

4
```



#### Sort

```text
5

4
```

↓

```text
4

5
```



#### Merge

```text
[
 [2],
 [1,4,5],
 [3]
]
```

---

# Visualization

```text
             Root

          (Row0,Col0)

               1

         /             \

(Row1,-1)             (Row1,+1)

     2                    3

       \                /

      (Row2,0)     (Row2,0)

          5            4
```

Storage

```text
Column -1

↓

Row1

↓

[2]
```

```text
Column 0

↓

Row0

↓

[1]
```

```text
↓

Row2

↓

[5,4]

↓

Sort

↓

[4,5]
```

---

# Time Complexity

Find Range

```text
O(N)
```

BFS

```text
O(N)
```

Sorting

Worst Case

```text
O(N log N)
```

Overall

```text
O(N log N)
```

---

# Space Complexity

Queues

```text
O(N)
```

3D Arrays

```text
O(N)
```

Overall

```text
O(N)
```

---

# Why 3D Vector?

Because we need

```text
Column

↓

Row

↓

Values
```

Structure

```text
positive[column][row]

↓

Vector of Values
```

Example

```text
positive[0][2]

↓

5

4
```

After sorting

```text
4

5
```

---

# Difference from GFG

| Feature                | GFG | LeetCode 987 |
| ---------------------- | :-: | :----------: |
| Group by Column        |  ✅  |       ✅      |
| Top to Bottom          |  ✅  |       ✅      |
| Track Row              |  ❌  |       ✅      |
| Sort Same Row & Column |  ❌  |       ✅      |
