# 📘 LeetCode 521: Longest Uncommon Subsequence I

## 🔗 Question Link


**Link:** [LeetCode 521 - Longest Uncommon Subsequence I](https://leetcode.com/problems/longest-uncommon-subsequence-i/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given two strings `a` and `b`.

Find the **length of the longest uncommon subsequence**.

### Uncommon Subsequence

A subsequence that:

* Exists in one string.
* **Does NOT** exist in the other string.

If no uncommon subsequence exists, return **-1**.

---

#  Example 1

```text
a = "aba"

b = "cdc"
```

Can `"aba"` be a subsequence of `"cdc"`?

```text
No
```

So,

```text
Longest Uncommon Subsequence = "aba"
```

Length

```text
3
```

Answer

```text
3
```

---

#  Example 2

```text
a = "abc"

b = "abc"
```

Both strings are exactly the same.

Every subsequence of `"abc"` is also present in the other string.

So,

```text
No uncommon subsequence
```

Answer

```text
-1
```

---

# Example 3

```
a = "aaaa"

b = "aaab"

```

Can `"aaab"` be a subsequence of `"aaaa"`?

```text
No
```

So,

```text
Longest Uncommon Subsequence = "aaab"
```

Length

```text
4
```

Answer

```text
4
```
---

# 🧠 Key Observation

Only **2 cases** are possible.


## Case 1

Strings are equal.

```text
a = "abc"

b = "abc"
```

Answer

```text
-1
```

Because every subsequence is common.


## Case 2

Strings are different.

```text
a = "abc"

b = "abd"
```

The whole string `"abc"` itself is **not** a subsequence of `"abd"`.

So,

```text
Longest Uncommon Subsequence = "abc"
```

Length

```text
3
```

Answer

```text
max(a.length(), b.length())
```

---

# 💡 Intuition

If both strings are different,

the **entire longer string** (or either string if same length) is already an uncommon subsequence.

No need to generate subsequences.

---

# 📌 Algorithm

### Step 1

Check if both strings are equal.

```cpp
if(a == b)
    return -1;
```

### Step 2

Otherwise,

return the maximum length.

```cpp
return max(a.size(), b.size());
```


#  Short Dry Run

### Input

```text
a = "abc"

b = "abd"
```

Check

```cpp
a == b
```

Result

```text
false
```

Return

```cpp
max(3,3)
```

Answer

```text
3
```

---

## Dry Run 2

### Input

```text
a = "abc"

b = "abc"
```

Check

```cpp
a == b
```

Result

```text
true
```

Return

```text
-1
```

---

# 🧠 Why `max(a.size(), b.size())`?

Example

```text
a = "abcd"

b = "abc"
```

Can `"abcd"` be a subsequence of `"abc"`?

```text
No
```

So,

```text
Longest Uncommon Subsequence

=

"abcd"
```

Length

```text
4
```

---


## ⏱️ Time Complexity

Comparing two strings

```text
O(N)
```

## 📦 Space Complexity

```text
O(1)
```
