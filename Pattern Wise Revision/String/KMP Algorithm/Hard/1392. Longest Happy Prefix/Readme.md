# 📝 LeetCode 1392 — Longest Happy Prefix

[1392. Longest Happy Prefix](https://leetcode.com/problems/longest-happy-prefix/)

Same Concept as GFG **Longest Prefix Suffix**

**No Equivalent Question on GFG**

---

# Problem Statement

Given a string `s`, find the **longest happy prefix** of `s`.

A happy prefix is a **non-empty prefix that is also a suffix**, but it cannot be equal to the entire string.

Return the longest happy prefix. If no such prefix exists, return an empty string `""`.

### Example 1

**Input:**

```text
s = "level"
```

**Output:**

```text
"l"
```

**Explanation:**

Prefixes of `"level"`:

* `"l"`
* `"le"`
* `"lev"`
* `"leve"`

Suffixes of `"level"`:

* `"l"`
* `"el"`
* `"vel"`
* `"evel"`

The longest common non-empty prefix and suffix is `"l"`.

### Example 2

**Input:**

```text
s = "ababab"
```

**Output:**

```text
"abab"
```

**Explanation:**

* Prefix: `"abab"`
* Suffix: `"abab"`

Both are equal, and `"abab"` is the longest valid answer.

### Example 3

**Input:**

```text
s = "leetcodeleet"
```

**Output:**

```text
"leet"
```

### Example 4

**Input:**

```text
s = "a"
```

**Output:**

```text
""
```

A single-character string has no non-empty proper prefix that is also a suffix.

---

# 🧠 Core Concept: Prefix, Suffix and LPS

### What is a Prefix?

A prefix is a substring that starts from the beginning of a string.

For `"ababab"`:

```text
a
ab
aba
abab
ababa
ababab
```

### What is a Suffix?

A suffix is a substring that ends at the end of a string.

For `"ababab"`:

```text
b
ab
bab
abab
babab
ababab
```

### What is a Happy Prefix?

A happy prefix is a prefix that is also a suffix, **excluding the complete string itself**.

For `"ababab"`:

```text
String:  a b a b a b
Prefix:  a b a b
Suffix:      a b a b
```

Therefore:

```text
Answer = "abab"
```

### What is LPS?

**LPS = Longest Proper Prefix which is also a Suffix.**

* **Longest:** Maximum possible length.
* **Proper prefix:** A prefix that is not equal to the entire string.
* **Suffix:** A substring ending at the end of the string.

The key observation is:

> The last value of the LPS array gives the length of the longest happy prefix.

For example:

```text
s = "ababab"

Index:  0 1 2 3 4 5
String: a b a b a b
LPS:    0 0 1 2 3 4
```

The last LPS value is `4`.

Therefore:

```cpp
return s.substr(0, 4);
```

Output:

```text
"abab"
```

---

# Approach: KMP + LPS

We can solve this problem using the LPS array from the **KMP (Knuth-Morris-Pratt) algorithm**.

### Steps

1. Create an LPS array of size `s.size()`, initialized with zeros.
2. Initialize:

   * `prefix = 0`
   * `suffix = 1`
3. Compare `s[prefix]` and `s[suffix]`.
4. If both characters match:

   * Store `prefix + 1` in `lps[suffix]`.
   * Increment both pointers.
5. If characters do not match:

   * If `prefix == 0`, store `0` and increment `suffix`.
   * Otherwise, move `prefix` back to `lps[prefix - 1]`.
6. After building the LPS array, return its last value.
7. Use `substr(0, len)` to extract the longest happy prefix.

**Important:** On a mismatch when `prefix > 0`, we do not increment `suffix`. We first try a shorter prefix using the LPS array.

---

# C++ Code

Your approach, with simple comments:

```cpp
class Solution {
public:
    int getLPSLength(string &s) {

        int n = s.size();
        vector<int> lps(n, 0);

        int prefix = 0;
        int suffix = 1;

        while (suffix < n) {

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

        return lps[n - 1];
    }

    string longestPrefix(string s) {

        int len = getLPSLength(s);

        return s.substr(0, len);
    }
};
```

---

# Code Explanation

### Part A: Create the LPS array

```cpp
int n = s.size();
vector<int> lps(n, 0);
```

Suppose:

```text
s = "ababab"
```

Initially:

```text
Index:  0 1 2 3 4 5
String: a b a b a b
LPS:    0 0 0 0 0 0
```

Every LPS value is initially `0`.

### Part B: Initialize pointers

```cpp
int prefix = 0;
int suffix = 1;
```

* `prefix` represents the length of the prefix currently being matched.
* `suffix` represents the index currently being processed.

We start `suffix` at `1` because the LPS value at index `0` is always `0`.

### Part C: When characters match

```cpp
if (s[prefix] == s[suffix]) {
    lps[suffix] = prefix + 1;

    prefix++;
    suffix++;
}
```

If the characters match, the matching prefix becomes one character longer.

For example, in `"ababab"`:

When `suffix = 2`:

```text
s[prefix] = s[0] = 'a'
s[suffix] = s[2] = 'a'
```

Both characters match.

Therefore:

```cpp
lps[2] = 1;
```

Then both pointers move forward.

### Part D: When characters mismatch

```cpp
else {
    if (prefix == 0) {
        lps[suffix] = 0;
        suffix++;
    }
    else {
        prefix = lps[prefix - 1];
    }
}
```

There are two cases.

**Case 1: `prefix == 0`**

```cpp
lps[suffix] = 0;
suffix++;
```

There is no shorter non-empty prefix to try, so the LPS value is `0`.

**Case 2: `prefix > 0`**

```cpp
prefix = lps[prefix - 1];
```

Instead of starting from zero, we reuse previously calculated LPS information to try a shorter prefix.

This is the main benefit of KMP.

### Part E: Return the final LPS value

```cpp
return lps[n - 1];
```

The last LPS value represents the length of the longest proper prefix that is also a suffix of the complete string.

### Part F: Extract the answer

```cpp
int len = getLPSLength(s);

return s.substr(0, len);
```

`substr(0, len)` means:

* Start from index `0`.
* Extract `len` characters.

For example:

```cpp
s = "ababab";
len = 4;
```

Therefore:

```cpp
s.substr(0, 4) = "abab";
```

---

# Detailed Dry Run

Consider:

```text
s = "ababab"
```

Initially:

```text
prefix = 0
suffix = 1

LPS = [0, 0, 0, 0, 0, 0]
```

### Step-by-step execution

| Step | `prefix` | `suffix` | Comparison | Action                             | Updated LPS     |
| ---- | -------: | -------: | ---------- | ---------------------------------- | --------------- |
| 1    |        0 |        1 | `a != b`   | Set `lps[1] = 0`, increment suffix | `[0,0,0,0,0,0]` |
| 2    |        0 |        2 | `a == a`   | Set `lps[2] = 1`; increment both   | `[0,0,1,0,0,0]` |
| 3    |        1 |        3 | `b == b`   | Set `lps[3] = 2`; increment both   | `[0,0,1,2,0,0]` |
| 4    |        2 |        4 | `a == a`   | Set `lps[4] = 3`; increment both   | `[0,0,1,2,3,0]` |
| 5    |        3 |        5 | `b == b`   | Set `lps[5] = 4`; increment both   | `[0,0,1,2,3,4]` |

Now:

```text
LPS = [0, 0, 1, 2, 3, 4]
```

The loop ends because `suffix == n`.

### Final calculation

```cpp
len = lps[n - 1];
len = lps[5];
len = 4;
```

Extract the first four characters:

```cpp
s.substr(0, 4);
```

**Output:**

```text
"abab"
```

---

##  📊 Another Example: `s = "level"`

```text
s = "level"
```

The LPS array is:

```text
Index:  0 1 2 3 4
String: l e v e l
LPS:    0 0 0 0 1
```

The last value is:

```cpp
len = lps[4];  // 1
```

Therefore:

```cpp
s.substr(0, 1);  // "l"
```

**Output:**

```text
"l"
```

---

##  ⚠️ Important Edge Cases

### Case 1: No happy prefix

```text
s = "abcd"
```

LPS:

```text
[0, 0, 0, 0]
```

The last value is `0`.

```cpp
s.substr(0, 0);
```

Output:

```text
""
```

### Case 2: Entire string repeats a pattern

```text
s = "aaaa"
```

LPS:

```text
[0, 1, 2, 3]
```

The last value is `3`.

Output:

```text
"aaa"
```

Notice that the answer is not `"aaaa"` because a happy prefix cannot be the entire string.

### Case 3: Single character

```text
s = "a"
```

LPS:

```text
[0]
```

Output:

```text
""
```

Your code handles all these cases correctly.

---

# ⏱️ Time and Space Complexity

Let `n` be the length of the string.

### Time Complexity: **O(n)**

* Building the LPS array takes `O(n)` time.
* Extracting the answer takes at most `O(n)` time.

Overall:

**O(n) + O(n) = O(n)**

### Space Complexity: **O(n)**

The LPS array stores `n` integers.

Therefore, auxiliary space complexity is **O(n)**.
