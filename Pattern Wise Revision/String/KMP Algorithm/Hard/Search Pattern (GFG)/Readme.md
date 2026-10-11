# 📝 GFG – Search Pattern (KMP Algorithm)

### 🔗 GFG Link

[Search Pattern (KMP Algorithm)](https://www.geeksforgeeks.org/problems/search-pattern0205/1)

### 🔗 Related LeetCode Problem

[28. Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/)

**Both questions use the KMP algorithm**, but there is one important difference:

* **LeetCode 28:** Returns the index of the first occurrence.
* **GFG Search Pattern:** Returns the starting indices of **all occurrences** of the pattern.

---

# Problem Statement

Given two strings, `txt` and `pat`, find all occurrences of `pat` in `txt`.

Return a vector containing the starting indices of all occurrences.

### Example 1

```text
txt = "abcab"
pat = "ab"

Output: [0, 3]
```

**Explanation:**

```text
txt = a b c a b
      ↑     ↑
      0     3
```

The pattern `"ab"` occurs at indices `0` and `3`.

### Example 2

```text
txt = "aaaaa"
pat = "aa"

Output: [0, 1, 2, 3]
```

**Explanation:** Overlapping occurrences are also counted.

```text
txt = a a a a a
     [a a]
       [a a]
         [a a]
           [a a]
```

Notice that the matches overlap. KMP must find all of them.

---

# Core Concept ⭐

**KMP = LPS Array + Pattern Matching**

KMP stands for **Knuth-Morris-Pratt**.

It efficiently searches for a pattern inside a text without repeatedly comparing characters that have already matched.

We use two pointers:

| Variable | Meaning                                                                    |
| -------- | -------------------------------------------------------------------------- |
| `first`  | Current index in `txt`                                                     |
| `second` | Current index in `pat`                                                     |
| `lps[i]` | Length of the longest proper prefix that is also a suffix for `pat[0...i]` |
| `ans`    | Stores the starting indices of all matches                                 |

### Why do we need LPS?

Suppose some characters match, but the next character does not.

Instead of restarting the pattern from index `0`, LPS tells us how much of the previously matched pattern can still be reused.

This avoids unnecessary comparisons.

---

# Complete Code 💻

Your code with comments for revision:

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

    vector<int> search(string &pat, string &txt) {
        vector<int> ans;

        int n = txt.size();
        int m = pat.size();

        if (m == 0 || n < m)
            return ans;

        // Build LPS for the pattern
        vector<int> lps(m, 0);
        lpsfind(lps, pat);

        int first = 0, second = 0;

        while (first < n) {

            if (txt[first] == pat[second]) {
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

            // Complete pattern found
            if (second == m) {
                ans.push_back(first - second);

                // Continue searching for overlapping matches
                second = lps[second - 1];
            }
        }

        return ans;
    }
};
```

---

# Part 1: Build the LPS Array

Before searching, we calculate the LPS array for `pat`.

### Example

```text
pat = "ABAB"
```

The LPS array is:

```text
Pattern: A  B  A  B
Index:   0  1  2  3
LPS:     0  0  1  2
```

### Dry Run of LPS

Initially:

```cpp
int prefix = 0, suffix = 1;
```

| Step | `prefix` | `suffix` | Comparison | Action                | LPS         |
| ---- | -------: | -------: | ---------- | --------------------- | ----------- |
| 1    |        0 |        1 | A vs B     | Mismatch, prefix is 0 | `[0,0,0,0]` |
| 2    |        0 |        2 | A vs A     | Match, set LPS to 1   | `[0,0,1,0]` |
| 3    |        1 |        3 | B vs B     | Match, set LPS to 2   | `[0,0,1,2]` |

Final result:

```text
LPS = [0, 0, 1, 2]
```

**Important:** LPS is built for `pat`, not for `txt`.

### Understanding the Mismatch Case

```cpp
prefix = lps[prefix - 1];
```

If `prefix > 0` and a mismatch occurs, we fall back to a shorter previously matched prefix.

We do not move `suffix` because we must try matching the same character again.

---

#  Part 2: Pattern Matching Dry Run 🔍

Let's take a useful example that contains **multiple matches, a mismatch, and overlapping occurrences**.

```text
txt = "ABABABC"
pat = "ABAB"
```

Expected output:

```text
[0, 2]
```

The pattern occurs at index `0` and index `2`.

## Step 1: Build LPS

For:

```text
pat = A B A B
      0 1 2 3

LPS = [0, 0, 1, 2]
```

Now we begin searching.

Initially:

```text
first = 0
second = 0
ans = []
```

Here:

* `first` points to a character in `txt`.
* `second` points to a character in `pat`.

## Step 2: Match the Characters

```text
txt = A B A B A B C
      0 1 2 3 4 5 6

pat = A B A B
      0 1 2 3
```

### Detailed Dry-Run Table

| Step | `first` | `second` | `txt[first]` | `pat[second]` | Action                       |
| ---: | ------: | -------: | ------------ | ------------- | ---------------------------- |
|    1 |       0 |        0 | A            | A             | Match                        |
|    2 |       1 |        1 | B            | B             | Match                        |
|    3 |       2 |        2 | A            | A             | Match                        |
|    4 |       3 |        3 | B            | B             | Match                        |
|    5 |       4 |        4 | —            | —             | Pattern found at `4 - 4 = 0` |
|    6 |       4 |        2 | A            | A             | Continue after LPS fallback , Now second = lps[second-1] = lps[4-1] = lps[3] = 2 |
|    7 |       5 |        3 | B            | B             | Match                        |
|    8 |       6 |        4 | —            | —             | Pattern found at `6 - 4 = 2` |

Let's understand the two most important steps.

### Step A: First Match Found

After matching `"ABAB"`:

```text
first = 4
second = 4
```

The pattern is completely matched because:

```cpp
second == m
```

We execute:

```cpp
ans.push_back(first - second);
```

Therefore:

```text
ans.push_back(4 - 4);
ans = [0];
```

The first occurrence starts at index `0`.

### Step B: Why Do We Execute This Line?

```cpp
second = lps[second - 1];
```

Since:

```text
LPS = [0, 0, 1, 2]
```

We get:

```cpp
second = lps[3];
second = 2;
```

**Why set `second = 2` instead of `second = 0`?**

Because `"ABAB"` has a proper prefix `"AB"` that is also a suffix.

```text
Pattern = A B A B
          └─┘
       Prefix = AB

Pattern = A B A B
              └─┘
            Suffix = AB
```

The last two characters of the matched pattern can be reused as the first two characters of the next potential match.

Therefore, we continue with:

```text
first = 4
second = 2
```

We do not move `first` backward.

### Step C: Second Match Found

Now:

```text
txt[first] = txt[4] = A
pat[second] = pat[2] = A
```

They match.

Next:

```text
first = 5
second = 3
```

The next characters are:

```text
txt[5] = B
pat[3] = B
```

They also match.

Now:

```text
first = 6
second = 4
```

The pattern is matched again.

Its starting index is:

```cpp
first - second = 6 - 4 = 2;
```

Therefore:

```text
ans = [0, 2]
```

The search ends when `first` reaches the end of `txt`.

**Final Output:**

```text
[0, 2]
```

---

# 6. Why Does KMP Find Overlapping Matches?

Consider:

```text
txt = "AAAAA"
pat = "AA"
```

Expected result:

```text
[0, 1, 2, 3]
```

The pattern appears at these positions:

```text
Index:  0 1 2 3 4
txt:    A A A A A
        └─┘
          └─┘
            └─┘
              └─┘
```

After finding a match, this line is executed:

```cpp
second = lps[second - 1];
```

For `pat = "AA"`:

```text
LPS = [0, 1]
```

After finding a match:

```cpp
second = lps[1];
second = 1;
```

We retain one matched character and continue searching.

If we instead reset `second = 0`, the search would still be possible, but we would lose the benefit of KMP's fallback mechanism and could repeat comparisons unnecessarily.

**Remember:** To find all occurrences, use the LPS fallback after every complete match.

---

# Important Code Explanation

### A. Why `if (m == 0 || n < m)`?

```cpp
if (m == 0 || n < m)
    return ans;
```

* If the pattern is empty, this code returns an empty vector.
* If the pattern is longer than the text, it cannot match.

This also prevents invalid pattern indexing when the pattern is empty.

### B. Why `first - second`?

```cpp
ans.push_back(first - second);
```

After a complete match:

* `first` points immediately after the matched section of `txt`.
* `second` equals the pattern length `m`.

Therefore:

```text
Starting index = first - m
               = first - second
```

### C. Why doesn't `first` move during LPS fallback?

```cpp
second = lps[second - 1];
```

The current text character has not been matched against the new pattern position yet.

We must compare that same text character again, so `first` stays unchanged.

---

# 8. Time and Space Complexity 📈

Let:

* `N` = length of `txt`
* `M` = length of `pat`
* `K` = number of occurrences found

| Operation       | Complexity   |
| --------------- | ------------ |
| Build LPS       | O(M)         |
| Search text     | O(N)         |
| Total time      | **O(N + M)** |
| Auxiliary space | **O(M)**     |
| Result vector   | O(K)         |

The overall space, including the returned result, is **O(M + K)**.

---

# 9. Pattern Recognition ⭐

Use **KMP + LPS** when a question asks you to:

* Find a pattern in a text efficiently.
* Find all occurrences of a substring.
* Handle overlapping matches.
* Avoid repeating comparisons after mismatches.

### Related Problems

1. [LeetCode 28 — Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/) — first occurrence.
2. [LeetCode 1392 — Longest Happy Prefix](https://leetcode.com/problems/longest-happy-prefix/) — longest proper prefix that is also a suffix.
3. [LeetCode 459 — Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/) — can use LPS.
