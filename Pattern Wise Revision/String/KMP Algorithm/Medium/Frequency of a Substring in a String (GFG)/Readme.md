

# 📝 GFG - Frequency of a Substring in a String

### GFG Link

[https://www.geeksforgeeks.org/problems/frequency-of-a-substring-in-a-string/1](https://www.geeksforgeeks.org/problems/frequency-of-a-substring-in-a-string/1)

---

# Problem Statement

Given two strings `s1` and `s2`, find how many times `s2` occurs as a substring of `s1`.

**Overlapping occurrences ko bhi count karna hai.**

### Example

```text
s1 = "gfggfg"
s2 = "gfg"
```

`"gfg"` occurs at:

```text
index 0 → gfg
index 3 → gfg
```

Therefore:

```text
Answer = 2
```

---

# 🔥 Important Example: Overlapping

```text
s1 = "aaaaa"
s2 = "aa"
```

Occurrences:

```text
index 0 → aa
index 1 → aa
index 2 → aa
index 3 → aa
```

Therefore:

```text
Answer = 4
```

Notice that occurrences overlap:

```text
a a a a a
└─┘
  └─┘
    └─┘
      └─┘
```

---

# Core Concept ⭐

Simple approach mein hum har index par `s2` ko match karte hain.

That takes:

```text
O(n × m)
```

Worst case mein TLE ho sakta hai.

So we use:

# KMP — Knuth Morris Pratt

KMP string searching ko efficiently karta hai:

```text
O(n × m)
       ↓
O(n + m)
```

KMP ka main idea:

> **Agar kuch characters already match ho chuke hain aur mismatch aa gaya, toh un matched characters ko dobara check mat karo.**

Iske liye hum **LPS array** use karte hain.

---

# What is LPS? ⭐⭐⭐

LPS = **Longest Proper Prefix which is also Suffix**

Thoda confusing lag sakta hai, so example se samjho.

Suppose:

```text
s2 = "abab"
```

For `"abab"`:

```text
Prefix:
"a"
"ab"
"aba"

Suffix:
"b"
"ab"
"bab"
```

Common:

```text
"ab"
```

So:

```text
LPS = 2
```

### Important:

**Proper prefix** ka matlab hai:

> Entire string ko prefix nahi le sakte.

For `"abab"`:

```text
Prefix "abab" ❌
```

isliye longest proper prefix `"ab"` hai.

---

# LPS Example

For:

```text
s2 = "ababaca"
```

LPS:

```text
Index:   0 1 2 3 4 5 6
String:  a b a b a c a
LPS:     0 0 1 2 3 0 1
```

Meaning:

```text
"a"       → 0
"ab"      → 0
"aba"     → 1
"abab"    → 2
"ababa"   → 3
"ababac"  → 0
"ababaca" → 1
```

---

# Why LPS is Useful?

Suppose:

```text
s2 = "abab"
```

and matching ke time:

```text
a b a b
✓ ✓ ✓ ✓
```

Agar mismatch ke baad kuch characters already matched hain, toh KMP LPS se decide karta hai:

> **Ab pattern ko kis position se continue karna hai?**

Instead of starting again from `j = 0`.

This saves repeated comparisons.

---

# Full KMP Code

```cpp id="n5k4e8"
class Solution {
  public:

    int countFreq(string &s1, string &s2) {

        int n = s1.size();
        int m = s2.size();

        // Build LPS array
        vector<int> lps(m, 0);

        int len = 0;
        int i = 1;

        while (i < m) {

            if (s2[i] == s2[len]) {
                lps[i] = len + 1;
                len++;
                i++;
            }
            else {

                if (len != 0) {
                    len = lps[len - 1];
                }
                else {
                    lps[i] = 0;
                    i++;
                }
            }
        }

        // Search s2 inside s1
        int count = 0;

        i = 0;
        int j = 0;

        while (i < n) {

            if (s1[i] == s2[j]) {
                i++;
                j++;
            }

            // Complete s2 found
            if (j == m) {
                count++;

                // Allows overlapping occurrences
                j = lps[j - 1];
            }

            // Mismatch
            else if (i < n && s1[i] != s2[j]) {

                if (j != 0) {
                    j = lps[j - 1];
                }
                else {
                    i++;
                }
            }
        }

        return count;
    }
};
```

---

# Part 1: LPS Array Banana

```cpp id="13v9ah"
vector<int> lps(m, 0);
```

Hum `s2` ke liye LPS array banayenge.

Initially:

```text
lps = [0, 0, 0, ...]
```

Then:

```cpp id="qpr1ps"
int len = 0;
int i = 1;
```

### `len`

`len` batata hai:

> Current longest matching prefix ki length.

### `i`

Pattern ke current character ko point karta hai.

---

# LPS Logic

```cpp id="mvlqbr"
if (s2[i] == s2[len])
```

Agar current characters same hain:

```text
s2[i] == s2[len]
```

then:

```cpp id="7q5f0y"
lps[i] = len + 1;
len++;
i++;
```

---

# If Characters Don't Match

```cpp id="rb7qkf"
else
```

Agar mismatch hua:

```cpp id="1d3n5a"
if (len != 0)
    len = lps[len - 1];
```

Hum `len` ko peeche le jaate hain.

**Important:** `i` ko immediately increase nahi karte.

Kyun?

Because maybe smaller prefix-suffix match ho sakta hai.

---

# Part 2: Searching

LPS banane ke baad actual searching start hoti hai.

```cpp id="1u7yib"
int count = 0;

i = 0;
int j = 0;
```

Here:

```text
i → s1
j → s2
```

So:

```text
s1 → i
s2 → j
```

---

# Character Match

```cpp id="fl4xgy"
if (s1[i] == s2[j]) {
    i++;
    j++;
}
```

Agar characters same hain:

```text
s1[i] == s2[j]
```

dono pointers aage move karenge.

---

# Complete Match

```cpp id="s0ewbt"
if (j == m)
```

Agar:

```text
j == s2.size()
```

matlab poora `s2` match ho gaya.

So:

```cpp id="32b6f3"
count++;
```

---

# ⭐ Most Important Line

```cpp id="w3ybd1"
j = lps[j - 1];
```

Ye **overlapping occurrences** count karne ke liye important hai.

Agar match complete ho gaya, toh `j = 0` nahi karte.

Instead LPS ki help se decide karte hain ki next match kaha se continue ho sakta hai.

---

# 🔥 Dry Run — Overlapping Example

Let's take:

```text
s1 = "aaaaa"
s2 = "aa"
```

## Step 1: LPS

Pattern:

```text
s2 = "aa"
```

LPS:

```text
Index:  0 1
s2:     a a
LPS:    0 1
```

Why?

For `"aa"`:

```text
Prefix = "a"
Suffix = "a"
```

Both same.

So:

```text
LPS[1] = 1
```

---

## Step 2: Search

Initial:

```text
i = 0
j = 0
count = 0
```

---

### Match 1

```text
s1[0] = a
s2[0] = a
```

Match:

```text
i = 1
j = 1
```

Again:

```text
s1[1] = a
s2[1] = a
```

Match:

```text
i = 2
j = 2
```

Now:

```text
j == m
2 == 2
```

Complete `"aa"` found.

```text
count = 1
```

Now:

```cpp
j = lps[j - 1];
```

So:

```text
j = lps[1]
  = 1
```

**Yahi overlapping ko possible banata hai.**

---

### Match 2

Now:

```text
i = 2
j = 1
```

Check:

```text
s1[2] = a
s2[1] = a
```

Match:

```text
i = 3
j = 2
```

Again complete match:

```text
count = 2
```

Then:

```text
j = lps[1]
  = 1
```

---

### Match 3

```text
i = 3
j = 1
```

```text
s1[3] = a
s2[1] = a
```

Match:

```text
i = 4
j = 2
```

Complete:

```text
count = 3
```

Then:

```text
j = 1
```

---

### Match 4

```text
i = 4
j = 1
```

```text
s1[4] = a
s2[1] = a
```

Match:

```text
i = 5
j = 2
```

Complete:

```text
count = 4
```

Then:

```text
j = 1
```

But:

```text
i = 5
n = 5
```

So:

```text
i < n
5 < 5 → false
```

Loop ends.

### Final Answer

```text
count = 4
```

---

# Dry Run Table

| Step  | `i` | `j` | Action       | `count` |
| ----- | --: | --: | ------------ | ------: |
| Start |   0 |   0 | Start        |       0 |
| 1     |   1 |   1 | `a == a`     |       0 |
| 2     |   2 |   2 | `"aa"` found |       1 |
| 3     |   2 |   1 | LPS reset    |       1 |
| 4     |   3 |   2 | `"aa"` found |       2 |
| 5     |   3 |   1 | LPS reset    |       2 |
| 6     |   4 |   2 | `"aa"` found |       3 |
| 7     |   4 |   1 | LPS reset    |       3 |
| 8     |   5 |   2 | `"aa"` found |       4 |

Answer:

```text
4
```

---

# 🧠 Why Normal Reset `j = 0` Is Not Used?

Suppose:

```text
s1 = "aaaaa"
s2 = "aa"
```

If after finding first `"aa"` we do:

```cpp
j = 0;
```

then we'd continue with:

```text
i = 2
j = 0
```

We would still find matches, but KMP's efficient searching relies on the **LPS value**, not blindly resetting to zero.

With:

```cpp
j = lps[j - 1];
```

we reuse the already-known matching information.

---

# Difference: Your Previous Method vs KMP

### Your previous method

```text
i = 0 → compare s2
i = 1 → compare s2
i = 2 → compare s2
...
```

If `s2` is long and many characters match before failing:

```text
O(n × m)
```

This can cause TLE.

### KMP

```text
Compare
   ↓
Mismatch
   ↓
Use LPS
   ↓
Don't repeat unnecessary comparisons
```

Therefore:

```text
O(n + m)
```

---

# Complexity ⭐

Let:

```text
n = s1.size()
m = s2.size()
```

### Time Complexity

```text
O(n + m)
```

Why?

* LPS construction → `O(m)`
* Searching `s2` in `s1` → `O(n)`

Therefore:

```text
O(m) + O(n)
= O(n + m)
```

### Space Complexity

```text
O(m)
```

Because we store:

```cpp
vector<int> lps(m);
```

---

# ⭐ Most Important KMP Lines

### LPS creation

```cpp
lps[i] = len + 1;
```

Means current prefix-suffix length is `len + 1`.

### On mismatch

```cpp
len = lps[len - 1];
```

Means:

> Try a smaller prefix that can still match.

### After complete match

```cpp
j = lps[j - 1];
```

Means:

> Match mil gaya, but overlapping match ke liye useful matched portion ko retain karo.
