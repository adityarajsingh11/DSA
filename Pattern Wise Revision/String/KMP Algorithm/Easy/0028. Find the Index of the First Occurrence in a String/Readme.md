# 📝 LeetCode 28 - Find the Index of the First Occurrence in a String

### LeetCode Link

[28. Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/)

### GFG Link

[Search Pattern (KMP Algorithm)](https://www.geeksforgeeks.org/problems/search-pattern0205/1)

(Not Exact Same)
---

# Problem Statement

Given two strings, `haystack` and `needle`, find the index of the **first occurrence of `needle` in `haystack`**.

* If `needle` is present, return its starting index.
* If `needle` is not present, return `-1`.

### Example 1

```text
haystack = "sadbutsad"
needle   = "sad"

Output: 0
```

**Explanation:** `"sad"` occurs at indices `0` and `6`. The first occurrence starts at index `0`.

### Example 2

```text
haystack = "leetcode"
needle   = "leeto"

Output: -1
```

**Explanation:** `"leeto"` is not present in `"leetcode"`.

---

# Core Concept ⭐

**Pattern Matching + KMP Algorithm + LPS Array**

KMP stands for **Knuth-Morris-Pratt**.

The main idea is to search for a pattern inside a string without repeatedly comparing characters that we have already matched.

### Important Terms

| Term       | Meaning                                      |
| ---------- | -------------------------------------------- |
| `haystack` | The main string in which we search           |
| `needle`   | The pattern we want to find                  |
| `LPS`      | Longest Proper Prefix which is also a Suffix |
| `first`    | Index for traversing `haystack`              |
| `second`   | Index for traversing `needle`                |

**Why use KMP?**

In a normal approach, after a mismatch, we may need to start matching again from the beginning of `needle`.

KMP uses the LPS array to decide where the pattern pointer should move, avoiding unnecessary comparisons.

---

# Complete Code 💻

Your code follows two steps:

1. Build the LPS array for `needle`.
2. Use the LPS array to search for `needle` in `haystack`.

```cpp
class Solution {
public:
    // Build the LPS array
    void lpsfind(vector<int>& lps, string s) {
        int prefix = 0, suffix = 1;

        while (suffix < s.size()) {
            if (s[prefix] == s[suffix]) {
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            }
            else {
                if (prefix == 0) {
                    lps[suffix] = 0;
                    suffix++;
                }
                else {
                    prefix = lps[prefix - 1];
                }
            }
        }
    }

    // Search needle in haystack using KMP
    int strStr(string haystack, string needle) {
        vector<int> lps(needle.size(), 0);

        lpsfind(lps, needle);

        int first = 0, second = 0;

        while (second < needle.size() &&
               first < haystack.size()) {

            if (needle[second] == haystack[first]) {
                first++;
                second++;
            }
            else {
                if (second == 0) {
                    first++;
                }
                else {
                    second = lps[second - 1];
                }
            }

            if (second == needle.size()) {
                return first - second;
            }
        }

        return -1;
    }
};
```

---

# Part 1: Understanding the LPS Array

The LPS array tells us how many characters can still be considered matched after a mismatch.

**Definition:** `lps[i]` stores the length of the longest proper prefix of `s[0...i]` that is also a suffix.

A proper prefix cannot be the entire string itself.

### Example

```text
String = "ABABAC"
```

Its LPS array is:

```text
String:  A  B  A  B  A  C
Index:   0  1  2  3  4  5
LPS:     0  0  1  2  3  0
```

For `"ABABA"`, the longest proper prefix that is also a suffix is `"ABA"`.

```text
ABABA
^^^       Prefix = ABA
  ^^^     Suffix = ABA
```

Therefore, `lps[4] = 3`.

For the last character `C`, no non-empty prefix matches a suffix, so `lps[5] = 0`.

## Understanding `lpsfind()`

### Step 1: Initialize pointers

```cpp
int prefix = 0, suffix = 1;
```

* `prefix`: length of the currently matched prefix.
* `suffix`: index for which we are calculating the LPS value.

We start `suffix` at `1` because `lps[0]` is always `0`.

### Step 2: When characters match

```cpp
if (s[prefix] == s[suffix]) {
    lps[suffix] = prefix + 1;
    prefix++;
    suffix++;
}
```

If the characters match, the matched prefix length increases by one.

For example:

```text
String: A B A
Index:  0 1 2
```

At index `2`:

```text
s[prefix] = s[0] = A
s[suffix] = s[2] = A
```

They match, so:

```cpp
lps[2] = prefix + 1;  // 1
```

### Step 3: Mismatch when `prefix == 0`

```cpp
if (prefix == 0) {
    lps[suffix] = 0;
    suffix++;
}
```

No prefix is currently matched, so the LPS value is `0`.

We move to the next suffix index.

### Step 4: Mismatch when `prefix > 0`

```cpp
prefix = lps[prefix - 1];
```

This is the **most important line in LPS construction**.

Instead of resetting `prefix` to `0`, we use the previous LPS value to find a shorter prefix that might still match.

Notice that `suffix` does **not** move here. We retry matching the same character against the new prefix position.

---

# Part 2: Searching Using KMP

After building LPS, we search for `needle` inside `haystack`.

```cpp
int first = 0, second = 0;
```

* `first` traverses `haystack`.
* `second` traverses `needle`.

### Case 1: Characters match

```cpp
if (needle[second] == haystack[first]) {
    first++;
    second++;
}
```

Both pointers move forward because we matched the current characters.

### Case 2: Mismatch and `second == 0`

```cpp
if (second == 0) {
    first++;
}
```

No characters of `needle` have matched yet.

Therefore, we move to the next character of `haystack`.

### Case 3: Mismatch and `second > 0`

```cpp
second = lps[second - 1];
```

Some characters matched before the mismatch.

Instead of moving `first` backward, KMP uses LPS to move `second` to a position where matching can continue.

**Important:** `first` remains unchanged in this case.

### Case 4: Pattern found

```cpp
if (second == needle.size()) {
    return first - second;
}
```

When `second` reaches the length of `needle`, the complete pattern has matched.

Since `first` has moved past the matched characters:

```text
Starting index = first - needle.size()
```

---

# Dry Run 🔍

Consider:

```text
haystack = "ABABDABACD"
needle   = "ABAC"
```

## Step 1: Build LPS for `needle`

```text
needle = A B A C
Index  = 0 1 2 3
LPS    = 0 0 1 0
```

Why?

* Index `0`: LPS is `0`.
* Index `1`: `A != B`, so LPS is `0`.
* Index `2`: `A == A`, so LPS is `1`.
* Index `3`: `B != C`. We fall back using LPS, then no prefix matches `C`, so LPS is `0`.

Therefore:

```text
LPS = [0, 0, 1, 0]
```

## Step 2: Search the pattern

```text
haystack = A B A B D A B A C D
index      0 1 2 3 4 5 6 7 8 9

needle   = A B A C
index      0 1 2 3
```

Initially:

```text
first = 0
second = 0
```

| Step | `haystack[first]` | `needle[second]` | Action                                |
| ---: | ----------------- | ---------------- | ------------------------------------- |
|    1 | A (index 0)       | A (index 0)      | Match; both move                      |
|    2 | B (index 1)       | B (index 1)      | Match; both move                      |
|    3 | A (index 2)       | A (index 2)      | Match; both move                      |
|    4 | B (index 3)       | C (index 3)      | Mismatch; `second = lps[2] = 1`       |
|    5 | B (index 3)       | B (index 1)      | Match; both move                      |
|    6 | D (index 4)       | A (index 2)      | Mismatch; `second = lps[2-1 = 1] = 0`       |
|    7 | D (index 4)       | A (index 0)      | Mismatch; `second == 0`, so `first++` |
|    8 | A (index 5)       | A (index 0)      | Match                                 |
|    9 | B (index 6)       | B (index 1)      | Match                                 |
|   10 | A (index 7)       | A (index 2)      | Match                                 |
|   11 | C (index 8)       | C (index 3)      | Match; complete pattern found         |

At the final step:

```text
first = 9
second = 4
```

Therefore:

```cpp
return first - second;
return 9 - 4;
return 5;
```

**Output: `5`**

The pattern `"ABAC"` starts at index `5` in `"ABABDABACD"`.

---

# Why Does KMP Not Move `first` Backward?

Suppose we have already matched:

```text
haystack = A B A B D ...
needle   = A B A C
```

Three characters matched before the mismatch.

The LPS value tells us that the matched part `"ABA"` has a proper prefix `"A"` that is also a suffix.

```text
ABA
^ ^
| |
A A
```

So, instead of restarting the entire pattern, we retain the useful match and set:

```cpp
second = lps[second - 1];
```

This avoids repeating comparisons and makes KMP efficient.

---

# Time and Space Complexity 📈

Let:

* `N` = length of `haystack`
* `M` = length of `needle`

| Operation        | Time Complexity |
| ---------------- | --------------- |
| Build LPS array  | O(M)            |
| Search using KMP | O(N)            |
| **Total**        | **O(N + M)**    |

**Space Complexity:** O(M) for the LPS array.

KMP is more efficient than the basic brute-force pattern search, which can take **O(N × M)** time in the worst case.

---

# Pattern Recognition ⭐

Recognize **KMP + LPS** when a problem asks you to:

* Find a pattern inside a string efficiently.
* Find the longest prefix that is also a suffix.
* Avoid repeating character comparisons after mismatches.
* Search for repeated patterns or prefixes in a string.
