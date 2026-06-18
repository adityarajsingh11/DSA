# Max Number of K-Sum Pairs (LeetCode 1679)

## Problem Summary

Given an array `nums` and an integer `k`.

In one operation, choose two numbers whose sum equals `k` and remove them from the array.

Return the maximum number of operations that can be performed.

---

## Example

Input:

```text
nums = [1,2,3,4]
k = 5
```

Possible pairs:

```text
1 + 4 = 5
2 + 3 = 5
```

Output:

```text
2
```

---

# Approach

### Step 1

Sort the array.

```text
[1,2,3,4]
```

### Step 2

Take two pointers:

```text
left  -> smallest element
right -> largest element
```

### Step 3

Find sum:

```text
sum = nums[left] + nums[right]
```

### Cases

#### Case 1

```text
sum == k
```

Pair found ✅

```text
count++
left++
right--
```

---

#### Case 2

```text
sum < k
```

Need a bigger sum.

```text
left++
```

---

#### Case 3

```text
sum > k
```

Need a smaller sum.

```text
right--
```

---

# Dry Run

Input:

```text
nums = [1,2,3,4]
k = 5
```

Sorted:

```text
[1,2,3,4]
```

### Iteration 1

```text
left = 1
right = 4

1 + 4 = 5
```

Pair found

```text
count = 1
```

Move:

```text
left++
right--
```

---

### Iteration 2

```text
left = 2
right = 3

2 + 3 = 5
```

Pair found

```text
count = 2
```

Loop ends.

Output:

```text
2
```

---


# Time Complexity

```text
O(n log n)
```

* Sorting → O(n log n)
* Two Pointer Traversal → O(n)

---

# Space Complexity

```text
O(1)
```
