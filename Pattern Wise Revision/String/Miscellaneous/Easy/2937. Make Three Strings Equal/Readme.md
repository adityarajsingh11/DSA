

# 📝 LeetCode 2937 - Make Three Strings Equal

### Leetcode Link

[LeetCode 2937 – Make Three Strings Equal](https://leetcode.com/problems/make-three-strings-equal/?utm_source=chatgpt.com)

### GFG Link

No direct GFG equivalent needed for this exact problem.

---

# 📌 Problem Statement

Tumhare paas 3 strings hain:

```text
s1
s2
s3
```

Tum kisi string ke **end se characters delete** kar sakte ho.

Goal:

> Teeno strings ko **equal** banana hai using minimum number of operations.

### Important

Hum sirf **last character delete** kar sakte hain.

Example:

```text
"abcde"
```

se hum bana sakte hain:

```text
"abcd"
"abc"
"ab"
"a"
""
```

Lekin:

```text
"abcde" → "acd"
```

nahi bana sakte, kyunki beech ka character delete nahi kar sakte.

---

# ⭐ Core Concept

Sabse important observation:

> Agar teeno strings ko equal banana hai, to final string teeno ka **common prefix** hona chahiye.

Example:

```text
s1 = "abcde"
s2 = "abcxy"
s3 = "abcpq"
```

Common prefix:

```text
abc
```

So:

```text
s1 = abc + de
s2 = abc + xy
s3 = abc + pq
```

Delete:

```text
s1 → delete "de" → "abc"
s2 → delete "xy" → "abc"
s3 → delete "pq" → "abc"
```

Total operations:

```text
2 + 2 + 2 = 6
```

---

# 🧠 Main Observation

We need to find:

```text
Longest Common Prefix
```

of all three strings.

Suppose common prefix length = `i`.

Then:

```text
s1 remaining = s1.size() - i
s2 remaining = s2.size() - i
s3 remaining = s3.size() - i
```

These remaining characters must be deleted.

Therefore:

```text
Answer =
(s1.size() - i)
+
(s2.size() - i)
+
(s3.size() - i)
```

---

# 💻 Your Code

```cpp
class Solution {
public:
    int findMinimumOperations(string s1, string s2, string s3) {

        int i = 0;
        int j = 0;
        int k = 0;

        while(i < s1.size() &&
              j < s2.size() &&
              k < s3.size()) {

            if(s1[i] == s2[j] && s1[i] == s3[k]) {
                i++;
                j++;
                k++;
            }
            else {
                break;
            }
        }

        // Agar koi common prefix hi nahi hai
        if(i == 0)
            return -1;

        return (s1.size() - i) +
               (s2.size() - j) +
               (s3.size() - k);
    }
};
```

---

# 🔍 Code Explanation

## 1. Three Pointers

```cpp
int i = 0;
int j = 0;
int k = 0;
```

We use:

```text
i → s1
j → s2
k → s3
```

Initially:

```text
s1: a b c d e
    ↑
    i

s2: a b c x y
    ↑
    j

s3: a b c p q
    ↑
    k
```

---

# 2. While Loop

```cpp
while(i < s1.size() &&
      j < s2.size() &&
      k < s3.size())
```

Why?

Because we can compare characters only while **all three strings still have characters**.

If any string ends, common prefix can't become longer.

---

# 3. Compare Characters

```cpp
if(s1[i] == s2[j] && s1[i] == s3[k])
```

This means:

```text
s1[i] == s2[j]
        AND
s1[i] == s3[k]
```

Therefore:

```text
s1[i] == s2[j] == s3[k]
```

Only when **all three characters are same**, we continue.

---

# 4. Move All Three Pointers

```cpp
i++;
j++;
k++;
```

Why all three?

Because we successfully matched one character in each string.

Example:

```text
s1 = a b c d
     ↑

s2 = a b c x
     ↑

s3 = a b c p
     ↑
```

All are `a`.

So move:

```text
s1 = a b c d
       ↑

s2 = a b c x
       ↑

s3 = a b c p
       ↑
```

Now compare `b`.

---

# 5. Mismatch

Suppose:

```text
s1 = a b c d e
s2 = a b c x y
s3 = a b c p q
```

At:

```text
c
```

all match.

Then:

```text
i = 3
j = 3
k = 3
```

Now:

```text
s1[3] = d
s2[3] = x
s3[3] = p
```

Not equal.

So:

```cpp
break;
```

We stop because:

> Common prefix ends here.

---

# 🧪 Detailed Dry Run

Take:

```text
s1 = "abcde"
s2 = "abcxy"
s3 = "abcpq"
```

### Initial

```text
i = 0
j = 0
k = 0
```


### 🔹 Iteration 1

```text
s1[0] = a
s2[0] = a
s3[0] = a
```

All same.

```text
i = 1
j = 1
k = 1
```

Common prefix:

```text
a
```


### 🔹 Iteration 2

```text
s1[1] = b
s2[1] = b
s3[1] = b
```

All same.

```text
i = 2
j = 2
k = 2
```

Common prefix:

```text
ab
```

### 🔹 Iteration 3

```text
s1[2] = c
s2[2] = c
s3[2] = c
```

All same.

```text
i = 3
j = 3
k = 3
```

Common prefix:

```text
abc
```

### 🔹 Iteration 4

```text
s1[3] = d
s2[3] = x
s3[3] = p
```

```text
d != x
d != p
```

So:

```cpp
break;
```

Pointers remain:

```text
i = 3
j = 3
k = 3
```

---

# 📊 Dry Run Table

| Step    | `s1[i]` | `s2[j]` | `s3[k]` | Result     | `i,j,k` |
| ------- | ------- | ------- | ------- | ---------- | ------- |
| Initial | —       | —       | —       | —          | `0,0,0` |
| 1       | `a`     | `a`     | `a`     | Match      | `1,1,1` |
| 2       | `b`     | `b`     | `b`     | Match      | `2,2,2` |
| 3       | `c`     | `c`     | `c`     | Match      | `3,3,3` |
| 4       | `d`     | `x`     | `p`     | ❌ Mismatch | Stop    |

So common prefix length:

```text
i = j = k = 3
```

---

# 🧮 Calculate Operations

Original:

```text
s1 = abcde
s2 = abcxy
s3 = abcpq
```

Common prefix:

```text
abc
```

Remaining:

```text
s1 → de → 2 deletions
s2 → xy → 2 deletions
s3 → pq → 2 deletions
```

Therefore:

```cpp
(s1.size() - i)
+
(s2.size() - j)
+
(s3.size() - k)
```

```text
= (5 - 3)
+ (5 - 3)
+ (5 - 3)

= 2 + 2 + 2

= 6
```

### Answer:

```text
6
```

---

# 🔴 Special Case: No Common Prefix

Suppose:

```text
s1 = "abc"
s2 = "xbc"
s3 = "ybc"
```

First characters:

```text
a
x
y
```

Already different.

Therefore:

```text
i = 0
j = 0
k = 0
```

There is **no common prefix**.

Can we make them equal?

❌ No.

Why?

Because we can only delete from the **end**.

We cannot remove `a` from the beginning of `"abc"`.

So:

```cpp
if(i == 0)
    return -1;
```

Answer:

```text
-1
```

---

# 🔥 Another Important Example

Consider:

```text
s1 = "abc"
s2 = "abc"
s3 = "abc"
```

Dry run:

```text
a → match
b → match
c → match
```

After loop:

```text
i = j = k = 3
```

Calculate:

```text
(3-3) + (3-3) + (3-3)
= 0
```

No operation required.

Answer:

```text
0
```

---

# 🧠 Why Is This Minimum?

This is the most important reasoning.

Suppose:

```text
s1 = abcde
s2 = abcxy
s3 = abcpq
```

The only characters we can **keep** while making all three equal are from their common prefix:

```text
abc
```

Everything after `abc` has to be deleted.

```text
abc | de
abc | xy
abc | pq
     ↑
   delete
```

Could we keep only `"ab"`?

Yes, but that would require deleting more characters.

```text
abcde → ab
abcxy → ab
abcpq → ab
```

Operations:

```text
3 + 3 + 3 = 9
```

But keeping `"abc"` requires:

```text
2 + 2 + 2 = 6
```

So **longest common prefix gives minimum deletions**.

---

# ⭐ Key Formula

If:

```text
L = length of longest common prefix
```

Then:

```text
Answer =
len(s1) - L
+ len(s2) - L
+ len(s3) - L
```

Your code uses:

```text
i = j = k = L
```

so:

```cpp
(s1.size() - i)
+
(s2.size() - j)
+
(s3.size() - k)
```

---

# ⏱️ Time Complexity

We compare characters only once.

If:

```text
n = min(s1.size(), s2.size(), s3.size())
```

then:

> **Time Complexity = O(n)**

More generally:

```text
O(min(|s1|, |s2|, |s3|))
```

---

# 💾 Space Complexity

We only use:

```cpp
int i, j, k;
```

No extra data structure.

Therefore:

> **Space Complexity = O(1)**
