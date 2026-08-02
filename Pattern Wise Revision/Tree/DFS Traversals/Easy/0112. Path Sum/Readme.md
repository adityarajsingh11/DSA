# 📝 LeetCode 112 – Path Sum

**Problem Link:**
[LeetCode 112 – Path Sum](https://leetcode.com/problems/path-sum/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given:

* Root of a binary tree
* An integer `targetSum`

Return

```text
true
```

if there exists **any Root → Leaf path** whose sum is exactly equal to `targetSum`.

Otherwise return

```text
false
```

---

# ❓ What is Root-to-Leaf?

A valid path must

```text
Start from Root

    ↓

End at Leaf Node
```

A **Leaf Node** is a node having

```text
Left = NULL

AND

Right = NULL
```

---

# Example 1

```text
              5
            /   \
           4     8
          /     / \
         11    13  4
        /  \        \
       7    2        1
```

Target

```text
22
```

Valid Path

```text
5

↓

4

↓

11

↓

2
```

Sum

```text
5 + 4 + 11 + 2

=

22
```

Output

```text
true
```

---

# Example 2

```text
      1
     / \
    2   3
```

Target

```text
5
```

Possible Paths

```text
1 → 2 = 3

1 → 3 = 4
```

No path equals 5.

Output

```text
false
```

---

# 💡 Key Observation

Instead of calculating the total sum from root to leaf,

keep **reducing the target** while moving down the tree.

At every node

```text
Remaining Target

=

Target - Current Node Value
```

When we reach a leaf,

check whether the remaining target equals the leaf value.

---

# 🧠 Intuition

Suppose

```text
Target = 22
```

Visit

```text
5
```

Remaining

```text
22 - 5

=

17
```

Visit

```text
4
```

Remaining

```text
17 - 4

=

13
```

Visit

```text
11
```

Remaining

```text
13 - 11

=

2
```

Visit

```text
2
```

Reached Leaf

Remaining becomes

```text
2
```
Here 2 == 2

Answer

```text
true
```

---

# Recursive Thinking

Create a recursive function

```cpp
hasPathSum(root, targetSum)
```

At every node

```text
Subtract current node value

↓

Search Left

OR

Search Right
```

If any path returns

```text
true
```

then answer is

```text
true
```

---

## Base Case 1

Tree is empty.

```text
root == NULL
```

Return

```cpp
false
```

Because no path exists.


## Base Case 2

Reached Leaf Node.

```text
Left == NULL

AND

Right == NULL
```

Now check

```text
targetSum == root->val
```

If yes

```cpp
return true;
```

Otherwise

```cpp
return false;
```

---

# Algorithm

```text
If root is NULL

↓

Return false

↓

If Leaf Node

↓

Check

target == node value

↓

Return true / false

↓

Subtract current node value

↓

Search Left

OR

Search Right

↓

Return Answer
```

---

# Dry Run

## Input

```text
              5
            /   \
           4     8
          /
         11
        /  \
       7    2
```

Target

```text
22
```
### Step 1

Visit

```text
5
```

Remaining

```text
22 - 5 = 17
```

Move Left.



### Step 2

Visit

```text
4
```

Remaining

```text
17 - 4 = 13
```

Move Left.

### Step 3

Visit

```text
11
```

Remaining

```text
13 - 11 = 2
```

Move Right.


### Step 4

Visit

```text
2
```

Leaf Node

Check

```text
targetSum == root->val

2 == 2
```

Yes

Return

```text
true
```

All recursive calls return

```text
true
```

Final Answer

```text
true
```

---

# Visualization

```text
Target = 22

        5
      /   \
     4     8
```

        ↓

```text
Remaining = 17

        4
       /
      11
```

        ↓

```text
Remaining = 13

       11
      /  \
     7    2
```

        ↓

```text
Remaining = 2

      2
```

       ↓

```text
Leaf

2 == 2

✅ True
```

---

# Why Use `||`?

We only need **one** Root → Leaf path.

Suppose

```text
Left Path

↓

false
```

Right Path

```text
↓

true
```

Overall answer

```text
true
```

Hence

```cpp
||
```

is used.

---

# Why Check Leaf Node?

Suppose

```text
        5
       /
      4
     /
    11
   /
  2
```

Target

```text
20
```

At node

```text
11
```

Remaining becomes

```text
0
```

But

```text
11
```

is **not a leaf**.

We cannot stop here.

The path must end at a **leaf node**.

---

# Complexity

Every node is visited once.

```text
Time : O(N)
```

Recursion stack depends on tree height.

```text
Space : O(H)
```

Where

```text
H = Height of Tree
```

Worst Case

```text
O(N)
```

Balanced Tree

```text
O(log N)
```
