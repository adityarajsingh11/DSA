# 📝 GFG — Longest Prefix Suffix

### GFG Link

[Longest Prefix Suffix](https://www.geeksforgeeks.org/problems/longest-prefix-suffix2527/1)

### LeetCode Link

There is no direct LeetCode equivalent that asks for exactly the same output. However, the LPS concept is used in [28. Find the Index of the First Occurrence in a String](https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/).

---

# Problem Statement

Given a string `s`, find the length of the **longest proper prefix that is also a suffix** of the string.

A proper prefix is a prefix that is **not equal to the entire string**.

### Example 1

```text
Input:  s = "abab"
Output: 2
```

Explanation:

Prefixes:

```text
a
ab
aba
```

Suffixes:

```text
b
ab
bab
```

The longest common prefix and suffix is:

```text
ab
```

Therefore:

```text
Answer = 2
```

### Example 2

```text
Input:  s = "aaaa"
Output: 3
```

Explanation:

```text
String: a a a a

Prefix: a a a
Suffix: a a a
```

The longest proper prefix that is also a suffix is `"aaa"`.

Therefore, the answer is `3`.

---

# Core Concept ⭐

**Pattern: KMP Algorithm + LPS Array Construction + Two Pointers**

LPS stands for:

**Longest Proper Prefix which is also a Suffix.**

Your solution constructs an LPS array and returns its last value.

### What is Prefix?

A prefix starts from the beginning of a string.

For `"ABAB"`:

```text
A
AB
ABA
```

### What is Suffix?

A suffix ends at the end of a string.

For `"ABAB"`:

```text
B
AB
BAB
```

### What is Proper Prefix?

A prefix that is not the complete string.

For `"ABAB"`, `"ABAB"` itself is not a proper prefix.

---

#  C++ Solution

```cpp
class Solution {
public:
    int getLPSLength(string &s) {

        vector<int> lps(s.size(), 0);

        int prefix = 0, suffix = 1;

        while(suffix < s.size()) {

            if(s[prefix] == s[suffix]) {

                lps[suffix] = prefix + 1;

                prefix++;
                suffix++;
            }
            else {

                if(prefix == 0) {

                    lps[suffix] = 0;
                    suffix++;
                }
                else {

                    prefix = lps[prefix - 1];
                }
            }
        }

        return lps[s.size() - 1];
    }
};
```

---

# Understand the LPS Array

Consider:

```text
s = "ABAB"
```

Initially:

```cpp
vector<int> lps(s.size(), 0);
int prefix = 0, suffix = 1;
```

LPS array:

```text
Index:  0  1  2  3
String: A  B  A  B
LPS:    0  0  0  0
```

Initially, all values are `0`.

We calculate the LPS value for each index starting from index `1`.

---

# Step-by-Step Code Explanation

## Step 1: Initialize the LPS Array

```cpp
vector<int> lps(s.size(), 0);
```

This creates an array of the same size as the string.

For example:

```text
s = "ABAB"

lps = [0, 0, 0, 0]
```

`lps[i]` stores the length of the longest proper prefix that is also a suffix for the substring `s[0...i]`.


## Step 2: Initialize Two Pointers

```cpp
int prefix = 0, suffix = 1;
```

* `prefix` represents the length of the currently matched prefix.
* `suffix` represents the index whose LPS value we are calculating.

Initially:

```text
Index:  0  1  2  3
String: A  B  A  B
        ↑  ↑
     prefix suffix
```

We start `suffix` at `1` because the LPS value at index `0` is always `0`.


## Step 3: Check Whether Characters Match

```cpp
if(s[prefix] == s[suffix]) {

    lps[suffix] = prefix + 1;

    prefix++;
    suffix++;
}
```

If both characters match, the length of the matching prefix increases.

Example:

```text
s = "ABAB"

Index:  0  1  2  3
String: A  B  A  B
        ↑     ↑
     prefix  suffix
```

At index `2`:

```text
s[prefix] = s[0] = A
s[suffix] = s[2] = A
```

They match.

Therefore:

```cpp
lps[2] = prefix + 1;
```

```text
lps[2] = 0 + 1 = 1
```

Then both pointers move forward.

## Step 4: Handle Mismatch When `prefix == 0`

```cpp
if(prefix == 0) {

    lps[suffix] = 0;
    suffix++;
}
```

If the characters do not match and `prefix == 0`, there is no shorter prefix to try.

Therefore, the LPS value for the current index is `0`.

Example:

```text
s = "AB"

A != B
```

So:

```text
lps[1] = 0
```

Then we move to the next index.

## Step 5: Handle Mismatch When `prefix > 0`

```cpp
prefix = lps[prefix - 1];
```

🔥 **This is the most important line in the KMP algorithm.**

When a mismatch occurs, we do not reset `prefix` to `0` immediately.

Instead, we use the previously calculated LPS value to find a shorter prefix that might still match.

For example:

```text
prefix = 5
```

Suppose:

```text
lps[prefix - 1] = lps[4] = 2
```

Then:

```cpp
prefix = 2;
```

The `suffix` pointer remains at the same index, and we try the comparison again.

This avoids unnecessarily repeating comparisons.

---

# Complete Dry Run


## Initial Setup

String:

```text
s = "ABCABDABCABCABD"
```

Tumhara code:

```cpp
vector<int> lps(s.size(), 0);
int prefix = 0, suffix = 1;
```

String ke characters aur indices:

```text
Index:    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14
String:   A B C A B D A B C A  B  C  A  B  D
```

Initially:

```text
prefix = 0
suffix = 1

LPS = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```

**Yaad rakho:**

* `prefix` → matching prefix ki next comparison position.
* `suffix` → jis index ka LPS calculate kar rahe hain.
* Match hone par `lps[suffix] = prefix + 1`.
* Mismatch par `prefix == 0` ho toh `suffix++`; otherwise `prefix = lps[prefix-1]`.

## Step 1: `suffix = 1`  

## `Prefix = 0`

Compare:

```text
s[prefix]  = s[0] = A
s[suffix]  = s[1] = B
```

Mismatch: `A != B`

`prefix == 0`, so:

```cpp
lps[1] = 0;
suffix++;
```

LPS:

```text
Index:  0 1 2 3 4 5 6 7 8 9 10 11 12 13 14
LPS:    0 0 0 0 0 0 0 0 0 0  0  0  0  0  0
```


## Step 2: `suffix = 2`

## `Prefix = 0`

Compare:

```text
s[0] = A
s[2] = C
```

Mismatch: `A != C`

`prefix == 0`, so `suffix++`.

```text
lps[2] = 0
```

LPS:

```text
[0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```


## Step 3: `suffix = 3`

## `prefix = 0`

Compare:

```text
s[0] = A
s[3] = A
```

Match! ✅

```cpp
lps[3] = prefix + 1;  // 1
prefix++;
suffix++;
```

Now:

```text
prefix = 1
suffix = 4
```

LPS:

```text
Index:  0 1 2 3 4 5 6 7 8 9 10 11 12 13 14
String: A B C A B D A B C A  B  C  A  B  D
LPS:    0 0 0 1 0 0 0 0 0 0  0  0  0  0  0
```


## Step 4: `suffix = 4`

## `prefix = 1`

Compare:

```text
s[1] = B
s[4] = B
```

Match! ✅

```cpp
lps[4] = prefix + 1;  // 2
prefix++;
suffix++;
```

Now:

```text
prefix = 2
suffix = 5
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```


## Step 5: `suffix = 5`

## `prefix = 2`

Compare:

```text
s[2] = C
s[5] = D
```

Mismatch: `C != D`

Lekin `prefix = 2`, so zero par reset nahi karenge!

```cpp
prefix = lps[prefix - 1];
```

Therefore:

```text
prefix = lps[1]
       = 0
```

**Important:** Is step par `suffix` aage nahi badhta. Hum same `suffix = 5` ke liye dobara comparison karenge.

LPS remains:

```text
[0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
```

### Same `suffix = 5`, second comparison

Ab:

```text
s[0] = A
s[5] = D
```

Mismatch again.

`prefix == 0`, so:

```cpp
lps[5] = 0;
suffix++;
```

Now:

```text
prefix = 0
suffix = 6
```


## Step 6: `suffix = 6`

## `prefix = 0`

Compare:

```text
s[0] = A
s[6] = A
```

Match! ✅

```text
lps[6] = 1
prefix = 1
suffix = 7
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0]
```


## Step 7: `suffix = 7`

## `prefix = 1`

Compare:

```text
s[1] = B
s[7] = B
```

Match! ✅

```text
lps[7] = 2
prefix = 2
suffix = 8
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0]
```


## Step 8: `suffix = 8`

## `prefix = 2`

Compare:

```text
s[2] = C
s[8] = C
```

Match! ✅

```text
lps[8] = 3
prefix = 3
suffix = 9
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 3, 0, 0, 0, 0, 0, 0]
```


## Step 9: `suffix = 9`

## `prefix = 3`

Compare:

```text
s[3] = A
s[9] = A
```

Match! ✅

```text
lps[9] = 4
prefix = 4
suffix = 10
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 3, 4, 0, 0, 0, 0, 0]
```


## Step 10: `suffix = 10`

## `prefix = 4`

Compare:

```text
s[4] = B
s[10] = B
```

Match! ✅

```text
lps[10] = 5
prefix = 5
suffix = 11
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 3, 4, 5, 0, 0, 0, 0]
```

## Step 11: `suffix = 11`

## `prefix = 5`

Compare:

```text
s[5] = D
s[11] = C
```

Mismatch: `D != C`

`prefix = 5`, so fallback:

```cpp
prefix = lps[prefix - 1];
```

```text
prefix = lps[4]
       = 2
```

`suffix` remains `11`.

### Same `suffix = 11`, second comparison

Now compare:

```text
s[2] = C
s[11] = C
```

Match! ✅

```text
lps[11] = prefix + 1
         = 2 + 1
         = 3
```

Then:

```text
prefix = 3
suffix = 12
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 3, 4, 5, 3, 0, 0, 0]
```

**Notice:** Ek mismatch ke baad humne `prefix = 5` se `prefix = 2` kiya. Isse pehle matched characters ko dobara start se check nahi karna pada.


## Step 12: `suffix = 12`

## `prefix = 3`

Compare:

```text
s[3] = A
s[12] = A
```

Match! ✅

```text
lps[12] = 4
prefix = 4
suffix = 13
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 3, 4, 5, 3, 4, 0, 0]
```


## Step 13: `suffix = 13`

## `prefix = 4`

Compare:

```text
s[4] = B
s[13] = B
```

Match! ✅

```text
lps[13] = 5
prefix = 5
suffix = 14
```

LPS:

```text
[0, 0, 0, 1, 2, 0, 1, 2, 3, 4, 5, 3, 4, 5, 0]
```



## Step 14: `suffix = 14`

## `prefix = 5`

Compare:

```text
s[5] = D
s[14] = D
```

Match! ✅

```text
lps[14] = 6
prefix = 6
suffix = 15
```

Ab `suffix == s.size()`, so loop stop ho jayega.


## Final LPS Array

String:

```text
Index:  0 1 2 3 4 5 6 7 8 9 10 11 12 13 14
String: A B C A B D A B C A  B  C  A  B  D
LPS:    0 0 0 1 2 0 1 2 3 4  5  3  4  5  6
```

Final answer:

```cpp
return lps[s.size() - 1];
```

```text
lps[14] = 6
```

**Output: `6`**

---

# Complete Dry Run Summary

| `suffix` | Compared characters | Result               | `prefix` after processing | `lps[suffix]` |
| -------: | ------------------- | -------------------- | ------------------------: | ------------: |
|        1 | A vs B              | Mismatch             |                         0 |             0 |
|        2 | A vs C              | Mismatch             |                         0 |             0 |
|        3 | A vs A              | Match                |                         1 |             1 |
|        4 | B vs B              | Match                |                         2 |             2 |
|        5 | C vs D, then A vs D | Mismatch             |                         0 |             0 |
|        6 | A vs A              | Match                |                         1 |             1 |
|        7 | B vs B              | Match                |                         2 |             2 |
|        8 | C vs C              | Match                |                         3 |             3 |
|        9 | A vs A              | Match                |                         4 |             4 |
|       10 | B vs B              | Match                |                         5 |             5 |
|       11 | D vs C, then C vs C | Fallback, then match |                         3 |             3 |
|       12 | A vs A              | Match                |                         4 |             4 |
|       13 | B vs B              | Match                |                         5 |             5 |
|       14 | D vs D              | Match                |                         6 |             6 |

## ⭐ Most Important Concept

```cpp
prefix = lps[prefix - 1];
```

Mismatch hone par:

* `suffix` same rehta hai.
* `prefix` ko previous valid prefix length par le jaate hain.
* Phir current suffix character ke saath dobara compare karte hain.

**KMP LPS pattern:** Match → LPS update → Both pointers move. 
Mismatch → fallback using previous LPS, without moving `suffix` until a match or `prefix == 0` occurs.


---

# Why Does the Last LPS Value Give the Answer?

```cpp
return lps[s.size() - 1];
```

The final LPS value represents the longest proper prefix that is also a suffix of the **entire string**.

For example:

```text
s = "ABAB"
```

The final LPS value is `2`.

```text
Prefix: ABAB
        └─┘

Suffix: ABAB
          └─┘
```

The common part is `"AB"`, whose length is `2`.

Therefore, the function returns `2`.

---

# Pattern Recognition ⭐

Whenever a question asks for:

* Longest proper prefix that is also a suffix.
* LPS array construction.
* Efficient string pattern matching.
* Prefix-suffix matching without repeating comparisons.

Think:

```text
KMP Algorithm
      ↓
LPS Array Construction
      ↓
Two Pointers + Prefix-Suffix Matching
```

### Important Connection

The LPS array is used in the KMP string-searching algorithm to efficiently find a pattern inside a text.

Your current code calculates the LPS array; it does not perform the complete pattern-searching operation.

---

# Complexity Analysis

Let `n` be the length of the string.

* **Time Complexity:** `O(n)` — each pointer advances or falls back through previously calculated LPS values.
* **Space Complexity:** `O(n)` — the LPS array requires `n` elements.

