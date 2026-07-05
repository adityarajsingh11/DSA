# LeetCode 485 - Max Consecutive Ones

## Problem Summary

You are given a binary array `nums` containing only `0` and `1`.

Return the **maximum number of consecutive 1's** in the array.

---

# Example 1

Input

```text
nums = [1,1,0,1,1,1]
```

Output

```text
3
```

Explanation

```text
Longest consecutive sequence of 1's

1 1 1

Length = 3
```

---

# Example 2

Input

```text
nums = [1,0,1,1,0,1]
```

Output

```text
2
```

---

# Key Observation

The window should contain **only 1's**.

Whenever a **0** is found,

the current window breaks.

So,

```text
Move the left pointer
just after the 0.
```

---

# Sliding Window Idea

Maintain two pointers:

```text
left

right
```

* `right` expands the window.
* `left` moves whenever a `0` is found.

Current window length:

```cpp
right - left + 1
```

---

# Approach

### Step 1

Initialize

```cpp
left = 0;

ans = 0;
```


### Step 2

Traverse using `right`.

```cpp
for(int right = 0; right < nums.size(); right++)
```


### Step 3

If current element is `0`

```cpp
if(nums[right] == 0)
{
    left = right + 1;
}
```

Meaning

```text
Current window ends.

Start a new window
after the zero.
```


### Step 4

Update answer.

```cpp
ans = max(ans, right - left + 1);
```

### Step 5

Return answer.

---

# Dry Run

### Input

```text
nums = [1,1,0,1,1,1]
```

Initially

```text
left = 0

ans = 0
```

| right | nums[right] | left |   Window   | Length | ans |
| ----: | :---------: | ---: | :--------: | -----: | --: |
|     0 |      1      |    0 |     [1]    |      1 |   1 |
|     1 |      1      |    0 |    [1,1]   |      2 |   2 |
|     2 |      0      |    3 | New Window |      0 |   2 |
|     3 |      1      |    3 |     [1]    |      1 |   2 |
|     4 |      1      |    3 |    [1,1]   |      2 |   2 |
|     5 |      1      |    3 |   [1,1,1]  |      3 |   3 |

Return

```text
3
```

---

# Visualization

```text
nums

1   1   0   1   1   1
↑       ↑
L       R

Window = [1,1]

Length = 2
```

After reaching `0`

```text
1   1   0   1   1   1
        ↑
      left = right+1

Window restarts
```

New window

```text
1   1   1

Length = 3
```

Answer

```text
3
```

---

# Why does `left = right + 1`?

Suppose

```text
nums = [1,1,0,1]
```

At

```text
right = 2
```

Current value

```text
0
```

A consecutive sequence of `1`s cannot include `0`.

So,

move `left` after the `0`.

```text
left = right + 1

left = 3
```

Now the new window starts from

```text
Index 3
```

---

## Time Complexity

```text
O(n)
```

Reason:

* The array is traversed only once.
* Each element is visited once by the `right` pointer.


## Space Complexity

```text
O(1)
```

Only two pointers and one answer variable are used.
