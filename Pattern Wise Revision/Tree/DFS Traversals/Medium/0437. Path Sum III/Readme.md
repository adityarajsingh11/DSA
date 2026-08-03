# 📝 LeetCode 437 – Path Sum III

**Problem Link:**
[LeetCode 437 – Path Sum III](https://leetcode.com/problems/path-sum-iii/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given

* Root of a binary tree
* An integer `targetSum`

Return the **number of paths** whose sum is equal to `targetSum`.

---

# ⚠️ Important Rules

The path

✅ Can start from **any node**

✅ Can end at **any node**

✅ Must move only

```text id="h3yr5d"
Parent

↓

Child
```

❌ Cannot move upward.

---

# Example

```text id="dqjld2"
          10
         /  \
        5   -3
       / \    \
      3   2    11
     / \   \
    3  -2   1
```

Target

```text id="em9gwr"
8
```

Valid Paths

```text id="ywjlwm1"
5

↓

3
```

Sum

```text id="jlwm2"
8
```


```text id="jlwm3"
5

↓

2

↓

1
```

Sum

```text id="jlwm4"
8
```


```text id="’wini5"
-3

↓

11
```

Sum

```text id="’wini6"
8
```

Answer

```text id="’wini7"
3
```

---

# ❓ Difference Between Path Sum I & III

## LeetCode 112

```text id="aujlwm8"
Root

↓

Leaf
```

Return

```text id="wvjlwm9"
true / false
```

Only one valid path is needed.


## LeetCode 437

```text id="jlwm10"
Any Node

↓

Any Node
```

Return

```text id="中文日韩11"
Count of all valid paths
```

---

# 💡 Key Observation

Every node can become

```text id="svjlwm12"
Starting Node
```

Example

```text id="a4jlwm13"
          10
         /  \
        5   -3
       / \    \
      3   2    11
     / \   \
    3  -2   1
```

Possible starting nodes

```text id="jlwm14"
10

5

-3

3

2

11

...
```

So checking only from the root is **not enough**.

---

# 🧠 Intuition

For every node,

pretend

```text id="jlwm15"
This node is the starting node.
```

Now count

```text id="jlwm16"
How many downward paths

have sum = target?
```

After that,

repeat the same process for

```text id="-ҩык17"
Left Subtree
```

and

```text id="】【：】【“】【18"
Right Subtree
```

---

# Two Recursive Functions

### Function 1

```cpp id="jlwm19"
dfs(node,target)
```

Purpose

```text id="വധി20"
Count paths

starting exactly

from this node.
```


### Function 2

```cpp id="ಚ21"
pathSum(root,target)
```

Purpose

```text id="js22"
Visit every node

and treat it as

a starting node.
```

---

# Visualization

```text id="cb23"
          10
         /  \
        5   -3
       / \    \
      3   2    11
     / \   \
    3  -2   1

```

Start from

```text id="ds24"
10
```

↓

Count paths.

Start from

```text id="ed25"
5
```

↓

Count paths.


Start from

```text id="fe26"
-3
```

↓

Count paths.

Repeat for every node.

---

# Algorithm

```text id="gf27"
For Every Node

↓

Treat it as Starting Node

↓

Count Downward Paths

↓

Move to Left Child

↓

Repeat

↓

Move to Right Child

↓

Repeat

↓

Return Total Count
```

---

# Dry Run

Tree

```text id="hg28"
          10
         /   \
        5     -3
       / \      \
      3   2      11
     / \   \
    3  -2   1
```

Target

```text id="ih29"
8
```


1. `pathSum()` → **chooses the starting node**
2. `dfs()` → **counts paths starting from that node**

Let's do a complete dry run.


## Step 1

Call

```cpp
pathSum(10,8)
```

This means

```text
Start from node 10
```

Now call

```cpp
dfs(10,8)
```



### dfs(10,8)

Current Node

```text
10
```

Need

```text
8
```

Check

```text
10 == 8 ?

No
```

Go Left

```text
dfs(5,-2)

because

8-10 = -2
```

Go Right

```text
dfs(-3,-2)
```


### dfs(5,-2)

Current

```text
5
```

Need

```text
-2
```

Check

```text
5==-2 ?

No
```

Go Left

```text
dfs(3,-7)
```

Go Right

```text
dfs(2,-7)
```

No valid path.

Returns

```text
0
```


### dfs(-3,-2)

Current

```text
-3
```

Need

```text
-2
```

Check

```text
-3==-2 ?

No
```

Go Right

```text
dfs(11,1)

because

-2-(-3)

=

1
```

Current

```text
11
```

Need

```text
1
```

Check

```text
11==1 ?

No
```

Return

```text
0
```


So

```text
dfs(10,8)

returns

0
```

Meaning

```text
No path

starting from 10
```


## Step 2

Now

```cpp
pathSum(5,8)
```

Now

```text
Start Node

=

5
```

Call

```cpp
dfs(5,8)
```


### dfs(5,8)

Current

```text
5
```

Need

```text
8
```

Check

```text
5==8 ?

No
```

Go Left

```text
dfs(3,3)

because

8-5

=

3
```

Go Right

```text
dfs(2,3)
```


### dfs(3,3)

Current

```text
3
```

Need

```text
3
```

Check

```text
3==3

YES ✅
```

Count

```text
1
```

Continue searching

Left

```text
dfs(3,0)
```

Right

```text
dfs(-2,0)
```

Both return

```text
0
```

Return

```text
1
```

We found

```text
5

↓

3
```

Sum

```text
8
```



### dfs(2,3)

Current

```text
2
```

Need

```text
3
```

Go Right

```text
dfs(1,1)

because

3-2

=

1
```

Current

```text
1
```

Need

```text
1
```

Check

```text
1==1

YES ✅
```

Count

```text
1
```

Return

```text
1
```

Found

```text
5

↓

2

↓

1
```

Sum

```text
8
```


Total from node

```text
5
```

is

```text
2 Paths
```


## Step 3

Now

```cpp
pathSum(-3,8)
```

Call

```cpp
dfs(-3,8)
```

Current

```text
-3
```

Need

```text
8
```

Go Right

```text
dfs(11,11)

because

8-(-3)

=

11
```

Current

```text
11
```

Need

```text
11
```

Check

```text
11==11

YES ✅
```

Count

```text
1
```

Found

```text
-3

↓

11
```


## Remaining Starting Nodes

Start from

```text
3
```

No path.

Start from

```text
2
```

No path.

Start from

```text
11
```

No path.

Start from

```text
7
```

No path.

...


## Final Count

From

```text
10
```

```text
0
```

From

```text
5
```

```text
2
```

From

```text
-3
```

```text
1
```

Others

```text
0
```

Total

```text
0

+

2

+

1

=

3
```


---

# Why Two Recursive Functions?

## First Function

```cpp id="fg53"
dfs()
```

Answers

```text id="gh54"
How many paths

start

from THIS node?
```


## Second Function

```cpp id="hi55"
pathSum()
```

Answers

```text id="ij56"
Which node

should become

the starting node?
```

Together,

they solve the complete problem.

---

# Why Subtract Target?

Suppose

```text id="jk57"
Target

=

8
```

Current Node

```text id="kl58"
5
```

Remaining

```text id="lm59"
8-5

=

3
```

Now children only need to make

```text id="mn60"
3
```

instead of

```text id="no61"
8
```

---

# Complexity

Let

```text id="op62"
N = Number of Nodes
```

Every node becomes a starting node.

Each DFS may visit many nodes.

Worst Case

```text id="pq63"
Time : O(N²)
```

Balanced Tree

Approximately

```text id="qr64"
O(N log N)
```

Space

```text id="rs65"
O(H)
```

(H = Height of Tree)

---

# Common Mistakes

❌ Thinking the path must start from the root.

It can start from **any node**.

---

❌ Thinking the path must end at a leaf.

It can end at **any node**.

---

❌ Moving upward in the tree.

Only

```text id="st66"
Parent

↓

Child
```

movement is allowed.

---

❌ Using only one DFS.

One DFS is needed to count paths,

another DFS is needed to change the starting node.

---
