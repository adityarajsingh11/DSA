# Max Consecutive Ones III (LeetCode 1004)

## Problem Summary

Given a binary array `nums` and an integer `k`, return the maximum number of consecutive `1`s in the array if you can flip at most `k` zeros.

---

## Example

Input:

```text
nums = [1,1,1,0,0,0,1,1,1,1,0]
k = 2
```

Output:

```text
6
```

Explanation:

Flip two zeros:

```text
[1,1,1,0,0,0,1,1,1,1,0]
         ↑ ↑

↓

[1,1,1,1,1,0,1,1,1,1,0]
```

Longest consecutive ones:

```text
6
```

---

## Pattern

```text
Sliding Window (Variable Size)
```


---

# Approach

Maintain a window:

```text
[left ... right]
```

Keep track of:

```text
zeros = number of zeros inside current window
```

### Expand Window

Move:

```cpp
right++
```

If:

```cpp
nums[right] == 0
```

then:

```cpp
zeros++;
```

### Shrink Window

If:

```cpp
zeros > k
```

Window becomes invalid.

Move:

```cpp
left++
```

until:

```cpp
zeros <= k
```

If removed element is zero:

```cpp
zeros--;
```

### Update Answer

For every valid window:

```cpp
ans = max(ans, right - left + 1);
```

---

# Dry Run

Input:

```text
nums = [1,1,1,0,0,0,1,1,1,1,0]
k = 2
```

Initial:

```text
left = 0
zeros = 0
ans = 0
```


### right = 0,1,2

```text
Window = [1,1,1]

zeros = 0
ans = 3
```


### right = 3

```text
Window = [1,1,1,0]

zeros = 1
ans = 4
```


### right = 4

```text
Window = [1,1,1,0,0]

zeros = 2
ans = 5
```


### right = 5

```text
Window = [1,1,1,0,0,0]

zeros = 3
```

Invalid:

```text
zeros > k
```

Move `left` until:

```text
zeros = 2
```

Now:

```text
left = 4
Window = [0,0]
```


### right = 6,7,8,9

Window grows:

```text
[0,0,1,1,1,1]
```

```text
zeros = 2
length = 6
```

```text
ans = 6
```

### right = 10

```text
Add 0

zeros = 3
```

Again shrink window until:

```text
zeros = 2
```

Length becomes smaller than 6.

## Final Answer

```text
ans = 6
```

---

## Time Complexity

```text
O(n)
```

Each element enters and leaves the window at most once.


## Space Complexity

```text
O(1)
```

