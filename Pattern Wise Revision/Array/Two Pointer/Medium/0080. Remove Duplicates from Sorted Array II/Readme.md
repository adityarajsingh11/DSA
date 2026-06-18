# Remove Duplicates from Sorted Array II (LeetCode 80)

## Problem Summary

Given a sorted array `nums`, remove duplicates **in-place** such that each unique element appears **at most twice**.

Return the number of valid elements `k`.

The first `k` elements of the array should contain the final answer.

---

## Example 1

Input:

```text
nums = [1,1,1,2,2,3]
```

Output:

```text
k = 5

nums = [1,1,2,2,3, _]
```

Explanation:

```text
1 appears 3 times

Keep only:
1,1

Final array:
[1,1,2,2,3]
```

---

## Example 2

Input:

```text
nums = [0,0,1,1,1,1,2,3,3]
```

Output:

```text
k = 7

nums = [0,0,1,1,2,3,3,_,_]
```

---

# Key Observation

Since the array is sorted:

```text
1 1 1 2 2 3
```

Duplicates are adjacent.

We can allow only:

```text
At most 2 occurrences
```

---

# Main Idea

Keep first two elements as they are.

Start checking from index:

```cpp
i = 2
```

If:

```cpp
nums[i] != nums[k - 2]
```

then current element is allowed.

Copy it:

```cpp
nums[k] = nums[i];
k++;
```

Otherwise:

```text
Skip it
```

because it would become the 3rd occurrence.

---

# Dry Run

Input:

```text
nums = [1,1,1,2,2,3]
```

Initially:

```text
k = 2
```

Array:

```text
[1,1,1,2,2,3]
```


### i = 2

```text
nums[i] = 1
nums[k-2] = nums[0] = 1
```

Same ❌

Skip



### i = 3

```text
nums[i] = 2
nums[k-2] = nums[0] = 1
```

Different ✅

Copy:

```text
nums[2] = 2

[1,1,2,2,2,3]

k = 3
```


### i = 4

```text
nums[i] = 2
nums[k-2] = nums[1] = 1
```

Different ✅

Copy:

```text
nums[3] = 2

[1,1,2,2,2,3]

k = 4
```


### i = 5

```text
nums[i] = 3
nums[k-2] = nums[2] = 2
```

Different ✅

Copy:

```text
nums[4] = 3

[1,1,2,2,3,3]

k = 5
```


## Final Answer

```text
k = 5

Valid Part:
[1,1,2,2,3]
```

---

# Why Compare with `k - 2`?

Because:

```text
Maximum 2 occurrences allowed.
```

If current element equals:

```text
nums[k-2]
```

then adding it would create a third occurrence.

So we skip it.

---

## Time Complexity

```text
O(n)
```

Single traversal.



## Space Complexity

```text
O(1)
```

No extra array used.

