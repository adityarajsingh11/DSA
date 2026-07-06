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
# Dry Run 

## Input Tree

```text
        1
      /   \
     2     3
    / \   / \
   4   5 6   7
```



# Step 1 : find()

Call

```cpp
find(root,0,l,r);
```

Initially

```text
l = 0
r = 0
```


## Visit 1

```text
Node = 1

Column = 0
```

```text
l = min(0,0)=0

r = max(0,0)=0
```

Go Left


## Visit 2

```text
Column = -1
```

```text
l = -1

r = 0
```

Go Left


## Visit 4

```text
Column = -2
```

```text
l = -2

r = 0
```

Return

Go Right of 2


## Visit 5

```text
Column = 0
```

```text
l = -2

r = 0
```

Return

Go Right of Root


## Visit 3

```text
Column = +1
```

```text
l = -2

r = 1
```

Go Left


## Visit 6

```text
Column = 0
```

```text
l = -2

r = 1
```

Return

Go Right


## Visit 7

```text
Column = +2
```

```text
l = -2

r = 2
```

Done.


Final

```text
l = -2

r = 2
```



# Step 2 : Create Arrays

Positive

```cpp
vector<vector<int>> positive(3);
```

Memory

```text
positive

0 -> []

1 -> []

2 -> []
```



Negative

```cpp
vector<vector<int>> negative(3);
```

Memory

```text
negative

0 -> []

1 -> []

2 -> []
```

Remember

```text
negative[2]

means

Column -2
```



# Step 3 : BFS

Initially

Queue

```text
q

1
```

Columns

```text
index

0
```



## Iteration 1

Pop

```text
Node = 1

Column = 0
```

Store

```cpp
positive[0].push_back(1);
```

Positive

```text
0 -> [1]

1 -> []

2 -> []
```

Push Left

```text
2

Column -1
```

Push Right

```text
3

Column +1
```

Queues

```text
q

2

3
```

Columns

```text
-1

1
```



## Iteration 2

Pop

```text
Node = 2

Column = -1
```

Store

```cpp
negative[1].push_back(2);
```

Negative

```text
0 -> []

1 -> [2]

2 -> []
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

Queues

```text
3

4

5
```

Columns

```text
1

-2

0
```



## Iteration 3

Pop

```text
Node = 3

Column = 1
```

Store

```cpp
positive[1].push_back(3);
```

Positive

```text
0 -> [1]

1 -> [3]

2 -> []
```

Push

```text
6

Column 0
```

Push

```text
7

Column 2
```

Queues

```text
4

5

6

7
```

Columns

```text
-2

0

0

2
```



## Iteration 4

Pop

```text
Node = 4

Column = -2
```

Store

```cpp
negative[2].push_back(4);
```

Negative

```text
0 -> []

1 -> [2]

2 -> [4]
```


## Iteration 5

Pop

```text
Node = 5

Column = 0
```

Store

```cpp
positive[0].push_back(5);
```

Positive

```text
0 -> [1 5]

1 -> [3]

2 -> []
```



## Iteration 6

Pop

```text
Node = 6

Column = 0
```

Store

```cpp
positive[0].push_back(6);
```

Positive

```text
0 -> [1 5 6]

1 -> [3]

2 -> []
```


## Iteration 7

Pop

```text
Node = 7

Column = 2
```

Store

```cpp
positive[2].push_back(7);
```

Positive

```text
0 -> [1 5 6]

1 -> [3]

2 -> [7]
```

Queue Empty.



## Arrays After BFS

Negative

```text
negative

0 -> []

1 -> [2]

2 -> [4]
```

Positive

```text
positive

0 -> [1 5 6]

1 -> [3]

2 -> [7]
```

# Step 4 : Merge Negative

Loop

```cpp
for(int i=2;i>0;i--)
```


## i = 2

```cpp
ans.push_back(negative[2]);
```

Answer

```text
[
 [4]
]
```



## i = 1

```cpp
ans.push_back(negative[1]);
```

Answer

```text
[
 [4],
 [2]
]
```



# Step 5 : Merge Positive

## i = 0

```cpp
ans.push_back(positive[0]);
```

Answer

```text
[
 [4],
 [2],
 [1,5,6]
]
```



## i = 1

```cpp
ans.push_back(positive[1]);
```

Answer

```text
[
 [4],
 [2],
 [1,5,6],
 [3]
]
```



## i = 2

```cpp
ans.push_back(positive[2]);
```

Answer

```text
[
 [4],
 [2],
 [1,5,6],
 [3],
 [7]
]
```


## Final Output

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

# Complete Visualization

```text


Find Column Range

l = -2

r = 2

-----------------------------------

Negative

0 -> []

1 -> []

2 -> []

Positive

0 -> []

1 -> []

2 -> []

-----------------------------------

After BFS

Negative

0 -> []

1 -> [2]

2 -> [4]

Positive

0 -> [1,5,6]

1 -> [3]

2 -> [7]

-----------------------------------

Merge

negative[2]
↓

[4]

negative[1]
↓

[2]

positive[0]
↓

[1,5,6]

positive[1]
↓

[3]

positive[2]
↓

[7]

-----------------------------------

Answer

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
