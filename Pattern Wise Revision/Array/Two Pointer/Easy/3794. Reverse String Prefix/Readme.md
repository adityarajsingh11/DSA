# 📝 LeetCode 3794 – Reverse String Prefix


# 🔗 Problem Link

[LeetCode 3794 – Reverse String Prefix](https://leetcode.com/problems/reverse-string-prefix/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given:

* A string `s`
* An integer `k`

Reverse only the **first `k` characters** of the string.

The remaining characters stay unchanged.

Return the modified string.

---

# Example 1

### Input

```text
s = "abcd"
k = 2
```

Reverse first 2 characters

```text
ab

↓

ba
```

Remaining

```text
cd
```

Final

```text
bacd
```

---

# Example 2

### Input

```text
s = "program"
k = 4
```

Reverse

```text
prog

↓

gorp
```

Remaining

```text
ram
```

Final

```text
gorpram
```

---

# Main Observation

We only reverse

```text
0 .......... k-1
```

Remaining part

```text
k .......... n-1
```

never changes.

---

# Visualization

Suppose

```text
s = "abcdef"

k = 4
```

Reverse only

```text
abcd
```

Result

```text
dcbaef
```

Notice

```text
ef
```

remains same.

---

# Intuition

Reversing a string always uses

```text
Two Pointers
```

One pointer starts from

```text
Left
```

Another starts from

```text
Right
```

Swap both.

Move inward.

Repeat.

---

# Algorithm

### Step 1

Take

```cpp
i=0;
```

### Step 2

Take

```cpp
j=k-1;
```

Because prefix ends at

```text
k-1
```

### Step 3

Swap

```cpp
swap(s[i],s[j]);
```

### Step 4

Move

```cpp
i++;

j--;
```


### Step 5

Continue until

```cpp
i<j
```
---

# Dry Run

Input

```text
s="abcdef"

k=4
```

Initial

```text
a b c d e f
↑     ↑
i     j
```

Swap

```text
d b c a e f
```

Move

```text
  ↑ ↑
  i j
```

Swap

```text
d c b a e f
```

Move

```text
i>j
```

Stop.

Answer

```text
dcbaef
```

---

# Complexity

### Time

```text
O(k)
```

Because only first `k` characters are reversed.


### Space

```text
O(1)
```

Only pointers are used.
