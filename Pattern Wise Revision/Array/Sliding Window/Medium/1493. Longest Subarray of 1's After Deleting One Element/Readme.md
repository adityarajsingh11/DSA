# Longest Subarray of 1's After Deleting One Element (LeetCode 1493)

## Problem Summary

Given a binary array `nums`, delete exactly one element and return the length of the longest non-empty subarray containing only `1`s.

---

## Example 1

Input:

```text
nums = [1,1,0,1]
```

Output:

```text
3
```

Explanation:

Delete the zero:

```text
[1,1,0,1]
     ↑

↓

[1,1,1]
```

Length:

```text
3
```

---

## Example 2

Input:

```text
nums = [0,1,1,1,0,1,1,0,1]
```

Output:

```text
5
```

---

## Pattern

```text
Sliding Window (Variable Size)
```

---

# Key Observation

We must delete exactly one element.

So our window can contain:

```text
At most 1 zero
```

Because that zero can be deleted.

Condition:

```text
zeroCount <= 1
```

---

# Approach

Maintain:

```text
left
right
zeroCount
```

### Expand Window

If:

```cpp
nums[right] == 0
```

then:

```cpp
zeroCount++;
```


### Shrink Window

If:

```text
zeroCount > 1
```

window becomes invalid.

Move:

```cpp
left++;
```

until:

```text
zeroCount <= 1
```

### Update Answer

Normally window length is:

```text
right - left + 1
```

But one element must be deleted.

Therefore:

```text
(right - left + 1) - 1
```

which becomes:

```cpp
right - left
```

Hence:

```cpp
ans = max(ans, right - left);
```

---

# Dry Run

Input:

```text
nums = [1,1,0,1]
```

### right = 0

```text
Window = [1]

zeroCount = 0

ans = 0
```



### right = 1

```text
Window = [1,1]

zeroCount = 0

ans = 1
```



### right = 2

```text
Window = [1,1,0]

zeroCount = 1

ans = 2
```


### right = 3

```text
Window = [1,1,0,1]

zeroCount = 1

ans = 3
```

Final:

```text
3
```

---

# Why `right - left` ?

Because:

```text
Window Size
=
right - left + 1
```

One element must be deleted:

```text
(right - left + 1) - 1

= right - left
```

That's why:

```cpp
ans = max(ans, right - left);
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

