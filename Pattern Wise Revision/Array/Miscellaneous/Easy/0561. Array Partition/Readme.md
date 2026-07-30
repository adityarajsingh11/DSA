# 📝 LeetCode 561 – Array Partition

**Problem Link:**
[LeetCode 561 – Array Partition](https://leetcode.com/problems/array-partition/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given an integer array `nums` of size **2n**.

Your task is to divide the array into **n pairs** such that the **sum of the minimum element of each pair** is **maximum**.

Return the maximum possible sum.

---

# Example 1

### Input

```text
nums = [1,4,3,2]
```

### One Possible Pairing

```text
(1,4)

(2,3)
```

Minimum of each pair

```text
1

2
```

Sum

```text
1 + 2 = 3
```


### Better Pairing

```text
(1,2)

(3,4)
```

Minimum of each pair

```text
1

3
```

Sum

```text
1 + 3 = 4
```

Output

```text
4
```

---

# 💡 Key Observation

We only care about the **minimum** element of every pair.

To maximize the sum of minimums,

we should make each minimum **as large as possible**.

The best way is:

✅ Sort the array.

✅ Pair adjacent elements.

---

# Why Adjacent Pairing Works?

Suppose

```text
nums = [1,2,3,4]
```

### Pairing 1

```text
(1,4)

(2,3)
```

Minimums

```text
1

2
```

Sum

```text
3
```


### Pairing 2

```text
(1,2)

(3,4)
```

Minimums

```text
1

3
```

Sum

```text
4
```

This is larger.

---

### Another Example

Sorted Array

```text
1 2 3 4 5 6
```

Adjacent Pairs

```text
(1,2)

(3,4)

(5,6)
```

Minimums

```text
1

3

5
```

Answer

```text
1 + 3 + 5 = 9
```

Notice that the minimum of every pair is always at the **even index**.

---

# Intuition

After sorting,

the smaller number in every adjacent pair becomes as large as possible.

If we pair a small number with a very large number,

the large number gets wasted because only the smaller number contributes to the answer.

Hence,

always pair neighbouring elements.

---

# Algorithm

```text
Sort the array

↓

Initialize sum = 0

↓

Traverse array with step = 2

(i = 0, 2, 4...)

↓

Add nums[i] into sum

↓

Return sum
```

---

# Dry Run

### Input

```text
nums = [6,2,6,5,1,2]
```

### Step 1

Sort

```text
1 2 2 5 6 6
```

### Step 2

Create Adjacent Pairs

```text
(1,2)

(2,5)

(6,6)
```

### Step 3

Take Minimum

```text
1

2

6
```

### Step 4

Sum

```text
1 + 2 + 6 = 9
```

Answer

```text
9
```

---

# Why Do We Add Only Even Indices?

After sorting,

```text
1 2 3 4 5 6
```

Pairs become

```text
(1,2)

(3,4)

(5,6)
```

Minimums are

```text
1

3

5
```

These are located at

```text
Index

0

2

4
```

Hence,

we simply add every alternate element starting from index **0**.

---

# Complexity

Sorting

```text
O(N log N)
```

Traversing Array

```text
O(N)
```

Overall

```text
Time  : O(N log N)

Space : O(1)
```
