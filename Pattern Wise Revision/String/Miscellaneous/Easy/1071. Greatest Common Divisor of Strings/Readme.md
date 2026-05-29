# Greatest Common Divisor of Strings (LeetCode 1071)

## Problem Summary

Given two strings `str1` and `str2`, return the largest string that can divide both strings.

A string `x` is said to divide a string `s` if `s` can be formed by concatenating `x` one or more times.

If no such string exists, return an empty string.

---

## Example 1

Input:

```text
str1 = "ABCABC"
str2 = "ABC"
```

Output:

```text
"ABC"
```

Explanation:

```text
"ABCABC" = "ABC" + "ABC"
"ABC" = "ABC"
```

So the greatest common divisor string is `"ABC"`.

---

## Example 2

Input:

```text
str1 = "ABABAB"
str2 = "ABAB"
```

Output:

```text
"AB"
```

Explanation:

```text
"ABABAB" = "AB" + "AB" + "AB"
"ABAB" = "AB" + "AB"
```

---

## Pattern

```text
Math (GCD) + String Manipulation
```

## Key Observation

If:

```text
str1 + str2 == str2 + str1
```

then a common divisor string exists.

The length of the answer is:

```text
gcd(str1.length(), str2.length())
```

The answer is:

```text
str1.substr(0, gcd_length)
```

## Time Complexity

```text
O(n + m)
```

where `n` and `m` are the lengths of the two strings.
