# Reverse Vowels of a String (LeetCode 345)

## Problem Summary

Given a string `s`, reverse only the vowels in the string and return the modified string.

The positions of non-vowel characters should remain unchanged.

Vowels are:

```text
A, E, I, O, U, a, e, i, o, u
```

---

## Example 1

Input:

```text
s = "hello"
```

Output:

```text
"holle"
```

Explanation:

```text
Vowels = e, o

After reversing:
o, e

Result = "holle"
```

---

## Example 2

Input:

```text
s = "leetcode"
```

Output:

```text
"leotcede"
```

Explanation:

```text
Vowels = e, e, o, e

After reversing:
e, o, e, e

Result = "leotcede"
```

---

## Pattern

```text
Two Pointers
```

---

## Approach

1. Place one pointer at the beginning (`start`).
2. Place another pointer at the end (`end`).
3. Move `start` until a vowel is found.
4. Move `end` until a vowel is found.
5. Swap both vowels.
6. Continue until `start >= end`.

---

## Key Observation

```text
Only vowels need to be reversed.
All other characters remain at their original positions.
```

---


## Time Complexity

```text
O(n)
```

Each character is visited at most once.

---

## Space Complexity

```text
O(1)
```

No extra data structure is used.

