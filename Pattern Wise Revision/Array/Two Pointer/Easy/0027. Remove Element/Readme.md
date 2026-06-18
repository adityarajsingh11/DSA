# Remove Element (LeetCode 27)

## Problem Summary

Given an integer array `nums` and an integer `val`, remove all occurrences of `val` **in-place**.

Return the number of elements remaining after removal.

The order of elements may change. The first `k` elements of the array should contain all elements that are not equal to `val`.

---

## Example 1

Input:

```text
nums = [3,2,2,3]
val = 3
```

Output:

```text
k = 2
nums = [2,2,_,_]
```

Explanation:

```text
Remove all occurrences of 3.

Remaining elements:
[2,2]
```

---

## Example 2

Input:

```text
nums = [0,1,2,2,3,0,4,2]
val = 2
```

Output:

```text
k = 5
nums = [0,1,3,0,4,_,_,_]
```

---

# Approach

Use two pointers:

```text
i -> Read Pointer
k -> Write Pointer
```

### Rule

If current element is not equal to `val`:

```cpp
nums[k] = nums[i];
k++;
```

Otherwise:

```text
Skip the element
```

---

# Dry Run

Input:

```text
nums = [3,2,2,3]
val = 3
```

Initially:

```text
k = 0
```

### i = 0

```text
nums[0] = 3
```

Equal to `val`

```text
Skip
```


### i = 1

```text
nums[1] = 2
```

Not equal to `val`

```cpp
nums[k] = nums[i]

nums[0] = 2
k++
```

Array:

```text
[2,2,2,3]
```


### i = 2

```text
nums[2] = 2
```

Not equal to `val`

```cpp
nums[1] = 2
k++
```

Array:

```text
[2,2,2,3]
```


### i = 3

```text
nums[3] = 3
```

Equal to `val`

```text
Skip
```


Final:

```text
k = 2
```

First `k` elements:

```text
[2,2]
```

---

## Time Complexity

```text
O(n)
```

One traversal of the array.


## Space Complexity

```text
O(1)
```

No extra array used.


