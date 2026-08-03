# 📝 LeetCode 1161 – Maximum Level Sum of a Binary Tree

**Problem Link:**
[LeetCode 1161 – Maximum Level Sum of a Binary Tree](https://leetcode.com/problems/maximum-level-sum-of-a-binary-tree/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given the **root** of a binary tree.

Find the **level** having the **maximum sum of node values**.

Return the **smallest level number** if multiple levels have the same maximum sum.

> **Note:** Root is at **Level 1**.

---

# Example

### Input

```text
          1
        /   \
       7     0
      / \
     7  -8
```


### Level 1

```text
1
```

Sum

```text
1
```


### Level 2

```text
7   0
```

Sum

```text
7
```


### Level 3

```text
7   -8
```

Sum

```text
-1
```

Maximum Sum

```text
7
```

Answer

```text
Level = 2
```

---

# 💡 Key Observation

Question contains

```text
Level

↓

Level Sum

↓

Maximum Level
```

Whenever a tree problem asks

* Level-wise
* Sum of each level
* Average of each level
* Maximum element of each level

Think immediately

```text
Queue

↓

Level Order Traversal (BFS)
```

---

# Why BFS?

DFS visits nodes

```text
Root

↓

Left

↓

Left

↓

...
```

It does not process nodes level by level.

BFS visits

```text
Level 1

↓

Level 2

↓

Level 3
```

Exactly what this question needs.

---

# Intuition

For every level,

calculate

```text
Sum of all nodes
```

Then compare

```text
Current Sum

↓

Maximum Sum
```

If current sum is greater,

update

```text
Maximum Sum

    ↓

Answer Level
```

---

# Visualization

Tree

```text
          1
        /   \
       7     0
      / \
     7  -8
```

Queue

```text
[1]
```


Process Level 1

```text
Sum = 1

Maximum = 1

Answer = Level 1
```

Queue

```text
7 0
```

Process Level 2

```text
Sum = 7

Maximum = 7

Answer = Level 2
```

Queue

```text
7 -8
```


Process Level 3

```text
Sum = -1
```

Maximum remains

```text
7
```

Final Answer

```text
2
```

---

# Algorithm

```text
Create Queue

↓

Push Root

↓

level = 1

↓

While Queue is not Empty

↓

Store Current Level Size

↓

Calculate Level Sum

↓

If Sum > Maximum Sum

↓

Update Maximum Sum

↓

Update Answer Level

↓

Push Left Child

↓

Push Right Child

↓

level++

↓

Repeat

↓

Return Answer Level
```

---

# Dry Run

## Input

```text
          1
        /   \
       7     0
      / \
     7  -8
```

Initially

```text
Queue = [1]

Level = 1

maxSum = -∞

answer = 1
```



## Level 1

```text
size = 1

sum = 0
```

Pop

```text
1
```

Sum

```text
1
```

Push

```text
7

0
```

Compare

```text
1 > -∞

Yes
```

Update

```text
maxSum = 1

answer = 1
```

Queue

```text
7 0
```

## Level 2

```text
size = 2

sum = 0
```

Pop

```text
7
```

Sum

```text
7
```

Push

```text
7

-8
```

Pop

```text
0
```

Sum

```text
7
```

Compare

```text
7 > 1

Yes
```

Update

```text
maxSum = 7

answer = 2
```

Queue

```text
7 -8
```



## Level 3

```text
size = 2

sum = 0
```

Pop

```text
7
```

Sum

```text
7
```

Pop

```text
-8
```

Sum

```text
-1
```

Compare

```text
-1 > 7

No
```

No update.

Queue becomes empty.

Return

```text
2
```

---

# Why `size = q.size()`?

Suppose Queue contains

```text
7 0
```

These nodes belong to

```text
Level 2
```

While processing,

their children

```text
7

-8
```

are added to the queue.

Without storing

```cpp
size = q.size();
```

we would continue processing the next level in the same iteration.

So

```cpp
int size = q.size();
```

keeps each level separate.

---

# Why `LLONG_MIN`?

Suppose all node values are negative.

Example

```text
-5

-10

-2
```

If

```cpp
maxSum = 0;
```

then

```text
-2 > 0
```

is false.

The answer would be incorrect.

Using

```cpp
LLONG_MIN
```

ensures the first level always updates `maxSum`.

---

# Why Use `>` Instead of `>=`?

The problem says:

> If multiple levels have the same maximum sum, return the **smallest level number**.

Suppose

```text
Level 2 Sum = 10

Level 4 Sum = 10
```

Using

```cpp
if(sum > maxSum)
```

keeps

```text
Level 2
```

as the answer.

If we used

```cpp
>=
```

then

```text
Level 4
```

would overwrite the answer, which is wrong.

---

# Complexity

Every node is visited exactly once.

```text
Time : O(N)
```

Queue stores at most one level.

```text
Space : O(N)
```
