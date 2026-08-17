# 📝 LeetCode 108 — Convert Sorted Array to Binary Search Tree

[LeetCode 108 – Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/?utm_source=chatgpt.com)

[GFG– Array to BST](https://www.geeksforgeeks.org/problems/array-to-bst4443/1?page=1&difficulty%5B%5D=0&category%5B%5D=Binary%2520Search%2520Tree&sortBy)


---

# Problem Statement

You are given a **sorted array** in ascending order.
-
You have to convert it into a **height-balanced Binary Search Tree (BST)**.

### Example

```text
Input:
[-10, -3, 0, 5, 9]
```

One valid answer:

```text
        0
       / \
     -3   9
     /   /
   -10  5
```

---

# What Does "Height-Balanced" Mean?

A Binary Tree is height-balanced when the heights of the left and right subtrees of every node differ by at most `1`.

For example:

```text
        0
       / \
     -3   9
     /   /
   -10  5
```

is balanced.

---

# Why Choose the Middle Element?

Suppose:

```text
nums = [1,2,3,4,5,6,7]
```

If we choose:

```text
mid = 3
nums[mid] = 4
```

Then:

```text
Left half:

[1,2,3]
```

and

```text
Right half:

[5,6,7]
```

So:

```text
          4
        /   \
       2     6
      / \   / \
     1   3 5   7
```

Perfectly balanced.

---

# Why Not Choose the First Element?

If we choose `1`:

```text
        1
         \
          2
           \
            3
             \
              4
```

This becomes a skewed tree.

That is not a height-balanced BST.

Therefore:

```text
Middle Element = Root
```

is the key idea.

---

# Dry Run

Input:

```text
[-10, -3, 0, 5, 9]
```

Indexes:

```text
Index:   0    1   2  3  4
Value: -10   -3   0  5  9
```


## 🔵 Call 1

```cpp
solve(nums, 0, 4)
```

Calculate:

```text
mid = 0 + (4 - 0) / 2
    = 2
```

Therefore:

```text
nums[2] = 0
```

Create:

```text
        0
```

Now:

```text
Left part:

[-10,-3]
```

Right part:

```text
[5,9]
```


## 🔵 Build Left Subtree

Call:

```cpp
solve(nums, 0, 1)
```

Calculate:

```text
mid = 0 + (1 - 0) / 2
    = 0
```

So:

```text
nums[0] = -10
```

Create:

```text
        0
       /
    -10
```

Now left of `-10`:

```cpp
solve(nums, 0, -1)
```

Since:

```text
0 > -1
```

return:

```text
NULL
```

## Build Right of `-10`

Call:

```cpp
solve(nums, 1, 1)
```

Calculate:

```text
mid = 1
```

So:

```text
nums[1] = -3
```

Create:

```text
        0
       /
     -10
       \
       -3
```

Then:

```text
solve(nums,1,0)
```

returns `NULL`.

And:

```text
solve(nums,2,1)
```

returns `NULL`.

So left subtree is:

```text
      -10
         \
         -3
```
---

## 🔵 Build Right Subtree of 0

Call:

```cpp
solve(nums, 3, 4)
```

Array portion:

```text
[5,9]
```

Calculate:

```text
mid = 3 + (4 - 3) / 2
    = 3
```

So:

```text
nums[3] = 5
```

Create:

```text
        0
       / \
     -10  5
```


## Build Left of 5

Call:

```cpp
solve(nums, 3, 2)
```

Because:

```text
3 > 2
```

return:

```text
NULL
```



## Build Right of 5

Call:

```cpp
solve(nums, 4, 4)
```

Middle:

```text
mid = 4
```

So:

```text
nums[4] = 9
```

Create:

```text
        0
       / \
     -10  5
           \
            9
```


## Final Tree

```text
          0
        /   \
     -10     5
       \      \
       -3      9
```

This is a valid height-balanced BST.

> There can be more than one valid balanced BST depending on which middle element is chosen when the range has an even number of elements.

---

# Important Recursion Visualization

The recursion keeps dividing the array:

```text
[-10, -3, 0, 5, 9]
          ↓
          0
       /     \
 [-10,-3]   [5,9]
    ↓         ↓
   -10        5
     \         \
     -3         9
```

Think:

```text
Array
 ↓
Middle
 ↓
Divide into two halves
 ↓
Repeat
```

---

# Why Is It Balanced?

Because every time we choose the middle:

```text
        Middle
       /      \
  Left half  Right half
```

the number of nodes in the two subtrees is approximately equal.

Therefore, the height remains approximately:

```text
O(log N)
```

---

# Why `left` and `right` Are Passed?

Instead of creating new arrays, we pass the range:

```cpp
solve(nums, left, right)
```

For example:

```text
solve(nums, 0, 4)
```

means:

```text
Use nums[0...4]
```

Then:

```cpp
solve(nums, left, mid - 1)
```

means:

```text
Use left half
```

And:

```cpp
solve(nums, mid + 1, right)
```

means:

```text
Use right half
```

This avoids copying the array.

---

# Complexity

Let `N` = number of elements.

### Time

Every element becomes exactly one tree node:

```text
O(N)
```

### Extra Space

Recursion stack:

```text
O(log N)
```

because the resulting tree is balanced.

The nodes themselves require:

```text
O(N)
```

memory, but that is the output tree and is generally not counted as auxiliary space.
