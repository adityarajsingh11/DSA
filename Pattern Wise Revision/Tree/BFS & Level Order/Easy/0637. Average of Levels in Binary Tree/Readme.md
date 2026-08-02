# 📝 LeetCode 637 – Average of Levels in Binary Tree

**Problem Link:**
[LeetCode 637 – Average of Levels in Binary Tree](https://leetcode.com/problems/average-of-levels-in-binary-tree/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given the **root** of a binary tree.

Find the **average value of the nodes at each level** and return the answer as a vector.

---

# Example

### Input

```text
          3
        /   \
       9     20
            /  \
          15    7
```

Output

```text
[3.0, 14.5, 11.0]
```

Explanation

Level 0

```text
3
```

Average

```text
3 / 1 = 3.0
```



Level 1

```text
9 20
```

Average

```text
(9 + 20) / 2

=

14.5
```

Level 2

```text
15 7
```

Average

```text
(15 + 7) / 2

=

11.0
```


---

# 💡 Key Observation

The question asks for the answer **level by level**.

Whenever a tree problem contains words like

```text
Each Level

   ↓

Level Wise

   ↓

Same Depth
```

Immediately think

```text
Queue

↓

Level Order Traversal (BFS)
```

---

# 🤔 Why BFS?

##### DFS visits nodes like

```text
Root

↓

Left

↓

Left

↓

...
```

It does **not** process nodes level by level.



##### BFS visits

```text
Level 0

↓

Level 1

↓

Level 2
```

Exactly what we need.

---

#  Intuition

For every level,

we need

```text
Sum of all nodes

        ↓

Number of nodes

        ↓

Average = Sum / Count
```

How do we know how many nodes are present in one level?

Use

```cpp
int size = q.size();
```

This tells us

```text
Number of nodes present at the current level.
```

Process exactly those nodes.

---

# Visualization

Tree

```text
          3
        /   \
       9     20
            /  \
          15    7
```

Initially

```text
Queue

[3]
```

Process Level 0

```text
Queue

[3]

↓

size = 1
```

Sum

```text
3
```

Average

```text
3 / 1

=

3
```

Push children

```text
9

20
```

Queue

```text
[9,20]
```

Process Level 1

```text
size = 2
```

Sum

```text
9 + 20

=

29
```

Average

```text
29 / 2

=

14.5
```

Push

```text
15

7
```

Queue

```text
[15,7]
```

Process Level 2

```text
size = 2
```

Sum

```text
15 + 7

=

22
```

Average

```text
22 / 2

=

11
```

Queue becomes empty.

Done.

---

# Algorithm

```text
Create Queue

↓

Push Root

↓

While Queue is not Empty

↓

Store Current Level Size

↓

Initialize Sum = 0

↓

Process Exactly 'size' Nodes

↓

Add Node Value into Sum

↓

Push Left Child

↓

Push Right Child

↓

Average = Sum / Size

↓

Store Answer

↓

Repeat
```

---

# Dry Run

## Input

```text
          3
        /   \
       9     20
            /  \
          15    7
```

Initially

```text
Queue = [3]

Answer = []
```

### Level 0

```text
size = 1

sum = 0
```

Pop

```text
3
```

Sum

```text
3
```

Push

```text
9

20
```

Average

```text
3 / 1

=

3
```

Answer

```text
[3]
```

Queue

```text
9 20
```


### Level 1

```text
size = 2

sum = 0
```

Pop

```text
9
```

Sum

```text
9
```

Pop

```text
20
```

Sum

```text
29
```

Push

```text
15

7
```

Average

```text
29 / 2

=

14.5
```

Answer

```text
[3,14.5]
```

Queue

```text
15 7
```

### Level 2

```text
size = 2

sum = 0
```

Pop

```text
15
```

Sum

```text
15
```

Pop

```text
7
```

Sum

```text
22
```

Average

```text
22 / 2

=

11
```

Answer

```text
[3,14.5,11]
```

Queue becomes empty.

Return answer.

---

# Why `size = q.size()`?

Suppose the queue contains

```text
9 20
```

These are the nodes of

```text
Level 1
```

While processing them,

their children

```text
15

7
```

are added to the queue.

Without storing

```cpp
size = q.size();
```

we would continue processing

```text
15

7
```

in the same iteration,

mixing two different levels.

So,

```cpp
int size = q.size();
```

fixes the number of nodes belonging to the current level.

---

# Why `long long sum`?

Suppose

```text
Node Values

100000

100000

100000
```

Adding them using

```cpp
int
```

may overflow.

Using

```cpp
long long
```

prevents overflow.

---

# Why `(double)sum / size`?

Suppose

```text
Sum = 29

Size = 2
```

If we write

```cpp
sum / size
```

Result

```text
14
```

because integer division removes the decimal part.

Using

```cpp
(double)sum / size
```

Result

```text
14.5
```

which is correct.

---

# Complexity

Each node is visited exactly once.

```text
Time : O(N)
```

Queue stores at most one level.

```text
Space : O(N)
```
