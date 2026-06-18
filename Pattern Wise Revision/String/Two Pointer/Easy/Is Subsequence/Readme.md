# Is Subsequence (LeetCode 392)

## Problem Summary

Given two strings `s` and `t`, return `true` if `s` is a subsequence of `t`, otherwise return `false`.

A subsequence is formed by deleting some (or no) characters from a string without changing the relative order of the remaining characters.

---

## Example 1

Input:

```text
s = "abc"
t = "ahbgdc"
```

Output:

```text
true
```

Explanation:

```text
a h b g d c
↑   ↑     ↑

abc is present in the same order.
```

---

## Example 2

Input:

```text
s = "axc"
t = "ahbgdc"
```

Output:

```text
false
```

Explanation:

```text
a h b g d c
↑

x is not present.
```

---


## Approach

Use two pointers:

```text
i → traverses string s
j → traverses string t
```

### Rules

If characters match:

```cpp
s[i] == t[j]
```

Move both pointers:

```cpp
i++;
j++;
```

Otherwise:

```cpp
j++;
```

Keep searching in `t`.

If all characters of `s` are matched, then `s` is a subsequence of `t`.

---

## Dry Run

Input:

```text
s = "abc"
t = "ahbgdc"
```

| i | j | s[i] | t[j] | Action           |
| - | - | ---- | ---- | ---------------- |
| 0 | 0 | a    | a    | Match → i++, j++ |
| 1 | 1 | b    | h    | j++              |
| 1 | 2 | b    | b    | Match → i++, j++ |
| 2 | 3 | c    | g    | j++              |
| 2 | 4 | c    | d    | j++              |
| 2 | 5 | c    | c    | Match → i++, j++ |

Final:

```text
i = 3
s.size() = 3
```

Result:

```text
true
```

---


## Time Complexity

```text
O(n + m)
```

Where:

```text
n = s.length()
m = t.length()
```



## Space Complexity

```text
O(1)
```

---

## Key Observation

```text
Characters must appear in the same order.
They do not need to be adjacent.
```

Example:

```text
abc → ahbgdc ✅

ace → abcde ✅

aec → abcde ❌
```


