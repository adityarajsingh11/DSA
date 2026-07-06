# GFG - Vertical Traversal of Binary Tree

**GFG Question Link:**
[https://www.geeksforgeeks.org/problems/print-a-binary-tree-in-vertical-order/1](https://www.geeksforgeeks.org/problems/print-a-binary-tree-in-vertical-order/1)

---

# Problem Summary

Given a Binary Tree, print its **Vertical Order Traversal**.

Nodes lying in the same **vertical column** should be grouped together.

Return the nodes **column by column** from **leftmost** to **rightmost**.

---

# Example

```text
        1
      /   \
     2     3
    / \   / \
   4   5 6   7
```

Columns

```text
Column -2 : 4

Column -1 : 2

Column  0 : 1 5 6

Column +1 : 3

Column +2 : 7
```

Output

```text
[
 [4],
 [2],
 [1,5,6],
 [3],
 [7]
]
```

---

### Pattern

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
Column Wise Storage
```

---

# Key Idea

Assign every node a **Horizontal Distance (Column Number).**

```text
Root = 0

Left Child = Column - 1

Right Child = Column + 1
```

Example

```text
        1(0)
      /      \
   2(-1)    3(+1)
   /   \      \
4(-2) 5(0)   7(+2)
```

---

# Complete Algorithm

```text
Step 1

Find Leftmost and Rightmost Column

        ↓

Step 2

Create Positive & Negative Arrays

        ↓

Step 3

Perform BFS

        ↓

Step 4

Store Every Node According to Column

        ↓

Step 5

Merge Negative + Positive Arrays

        ↓

Return Answer
```

---

# Step 1 : Find Column Range

Function

```cpp
find(root,0,l,r);
```

Purpose

```text
Find

Minimum Column

Maximum Column
```

Initially

```text
l = 0

r = 0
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

After DFS

```text
l = -2

r = +1
```

## Why Find l and r?

Because vector cannot have negative index.

We need to know

```text
How many

Negative Columns

Positive Columns
```

before creating arrays.



# Step 2 : Create Arrays

Positive Columns

```cpp
vector<vector<int>> positive(r+1);
```

Example

```text
positive

0

1

2

3
```

Negative Columns

```cpp
vector<vector<int>> negative(abs(l)+1);
```

Example

```text
negative

0

1

2
```

Notice

```text
Column -2

↓

negative[2]
```

because vectors cannot use negative indices.



# Step 3 : BFS Traversal

Queues

```cpp
queue<Node*> q;

queue<int> index;
```

One queue stores

```text
Node
```

Second queue stores

```text
Column Number
```

Initially

```text
q

1
```

```text
index

0
```



# Step 4 : Store According to Column

If

```cpp
pos >= 0
```

Store inside

```cpp
positive[pos]
```

Otherwise

```cpp
negative[abs(pos)]
```

Example

```text
Column -2

↓

negative[2]

↓

[4]
```

```text
Column 0

↓

positive[0]

↓

[1,5,6]
```

---

# BFS Dry Run

Tree

```text
        1
      /   \
     2     3
    / \   / \
   4   5 6   7
```

---

Initially

```text
Queue

1

Column

0
```


Visit 1

```text
positive[0]

↓

1
```

Push

```text
2

Column -1
```

Push

```text
3

Column +1
```



Visit 2

```text
negative[1]

↓

2
```

Push

```text
4

Column -2
```

Push

```text
5

Column 0
```


Visit 3

```text
positive[1]

↓

3
```

Push

```text
6

Column 0
```

Push

```text
7

Column +2
```


Visit Remaining Nodes

Finally

Negative

```text
negative[2]

↓

4

negative[1]

↓

2
```

Positive

```text
positive[0]

↓

1 5 6

positive[1]

↓

3

positive[2]

↓

7
```

# Step 5 : Merge Arrays

#### Negative

Traverse **Backwards**

```cpp
for(int i=negative.size()-1;i>0;i--)
```

Reason

```text
Need

-2

↓

-1
```

Example

```text
negative

0 -> []

1 -> [2]

2 -> [4]
```

Output

```text
[4]

↓

[2]
```


### Positive

Traverse Normally

```cpp
for(int i=0;i<positive.size();i++)
```

Output

```text
[1,5,6]

↓

[3]

↓

[7]
```


### Final Answer

```text
[
 [4],
 [2],
 [1,5,6],
 [3],
 [7]
]
```

---

# Visualization

```text
                Root

                 0
                 │
                 1
       ┌─────────┴─────────┐
      -1                  +1
       │                   │
      2                    3
     / \                  / \
   -2   0               0    +2
    │    │              │      │
    4    5              6      7
```

Store

```text
Column -2 → [4]

Column -1 → [2]

Column  0 → [1,5,6]

Column +1 → [3]

Column +2 → [7]
```

---

# Time Complexity

### Finding Column Range

```text
O(N)
```

### BFS Traversal

```text
O(N)
```

### Merge Arrays

```text
O(N)
```

Overall

```text
O(N)
```

---

# Space Complexity

Queues

```text
O(N)
```

Positive & Negative Arrays

```text
O(N)
```

Overall

```text
O(N)
```
---

# Difference Between GFG and LeetCode 987

**LeetCode Question Link:**
[https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

Your solution works perfectly for **GFG**, but **cannot be used directly for LeetCode 987**.

### Why?

Your code stores only:

```text
Column
        ↓
Values
```

Example

```text
Column 0

↓

1 5 4
```

But **LeetCode 987** requires:

```text
Column
        ↓
Row
        ↓
Sort Values (if same row & same column)
```

Example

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

Both `5` and `4` are at:

```text
Row = 2

Column = 0
```

LeetCode requires

```text
[1,4,5]
```

because values at the same row and column must be sorted.

Your BFS produces

```text
[1,5,4]
```

which is incorrect for LeetCode.

### Summary

| Feature                                | GFG | LeetCode 987 |
| -------------------------------------- | :-: | :----------: |
| Group by Column                        |  ✅  |       ✅      |
| Top to Bottom                          |  ✅  |       ✅      |
| Sort values when Row & Column are same |  ❌  |       ✅      |

**Conclusion:**

* **GFG:** Horizontal Distance + BFS is enough.
* **LeetCode 987:** You must also track the **row** and sort values for nodes that share the same **row and column**.
