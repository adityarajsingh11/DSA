# 📝 LeetCode 459 – Repeated Substring Pattern

### LeetCode Link

[459. Repeated Substring Pattern](https://leetcode.com/problems/repeated-substring-pattern/)

### 🔗 GFG Link

[Repetition of a Substring n Times](https://www.geeksforgeeks.org/dsa/find-given-string-can-represented-substring-iterating-substring-n-times/)

---

# Problem Statement

Given a string `s`, check whether it can be constructed by repeating one of its proper substrings multiple times.

Return `true` if it can be formed by repeating a substring; otherwise, return `false`.

### Example 1

```text
Input:  s = "abab"
Output: true
```

**Explanation:**

```text
"ab" + "ab" = "abab"
```

The substring `"ab"` repeats twice.

### Example 2

```text
Input:  s = "aba"
Output: false
```

No substring can be repeated to form `"aba"`.

### Example 3

```text
Input:  s = "abcabcabc"
Output: true
```

**Explanation:**

```text
"abc" + "abc" + "abc" = "abcabcabc"
```

---

# Method 1 – Brute Force ⭐

## Core Concept

Try every possible substring length from `1` to `n/2`.

Why `n/2`?

A repeating substring must occur at least twice. Therefore, its length cannot be greater than half the original string's length.

For each length:

1. Take the prefix of that length as `pattern`.
2. Repeat it until `temp` reaches or exceeds the length of `s`.
3. If `temp == s`, return `true`.
4. If no pattern works, return `false`.

## Complete Code 💻

```cpp
class Solution {
public:
    bool repeatedSubstringPattern(string s) {
        int n = s.size();

        for (int len = 1; len <= n / 2; len++) {

            string pattern = s.substr(0, len);
            string temp = "";

            while (temp.size() < n) {
                temp += pattern;
            }

            if (temp == s) {
                return true;
            }
        }

        return false;
    }
};
```

## Dry Run 🔍

Consider:

```text
s = "abab"
n = 4
```

### Iteration 1: `len = 1`

```cpp
string pattern = s.substr(0, 1);
```

Therefore:

```text
pattern = "a"
```

Build `temp`:

| Iteration | `temp`   |
| --------- | -------- |
| 1         | `"a"`    |
| 2         | `"aa"`   |
| 3         | `"aaa"`  |
| 4         | `"aaaa"` |

Now:

```text
temp = "aaaa"
s    = "abab"
```

They are not equal, so continue.

### Iteration 2: `len = 2`

```cpp
string pattern = s.substr(0, 2);
```

Therefore:

```text
pattern = "ab"
```

Build `temp`:

| Iteration | `temp`   |
| --------- | -------- |
| 1         | `"ab"`   |
| 2         | `"abab"` |

Now:

```text
temp = "abab"
s    = "abab"
```

Both strings match.

```cpp
return true;
```

**Output: `true`**

## Time and Space Complexity 📈

Let `n` be the length of `s`.

* **Time Complexity: O(n²)** in the worst case, accounting for repeated string construction and comparison.
* **Space Complexity: O(n)** for the temporary strings.

**Pattern:** Brute Force + String Simulation.

---

# Method 2 – KMP + LPS Array 🚀

This method uses the **Longest Prefix Suffix (LPS)** array.

Since you have already studied KMP, focus on the key observation and formula.

## Core Concept ⭐

`lps[i]` stores the length of the longest proper prefix that is also a suffix of the substring `s[0...i]`.

Consider:

```text
s = "ababab"
```

Its LPS array is:

```text
String:  a  b  a  b  a  b
Index:   0  1  2  3  4  5
LPS:     0  0  1  2  3  4
```

The last LPS value is:

```text
lps[n - 1] = 4
```

This means the longest proper prefix that is also a suffix has length `4`.

### The Important Formula

Let:

* `n` = length of the string
* `len` = last value of the LPS array

The candidate repeating substring length is:

$$
\text{Pattern Length} = n - \text{len}
$$

For `"ababab"`:

```text
n = 6
len = 4

Pattern length = 6 - 4 = 2
```

The candidate pattern is `"ab"`.

Now check whether the original string's length is divisible by the candidate pattern length:

```text
6 % 2 == 0
```

The condition is satisfied, so the answer is `true`.

### Final Condition

```cpp
len > 0 && n % (n - len) == 0
```

Both conditions are necessary:

* `len > 0`: a non-empty prefix is also a suffix.
* `n % (n - len) == 0`: the candidate pattern length divides the entire string length.

---

## Complete Code 💻

```cpp
class Solution {
public:
    bool repeatedSubstringPattern(string s) {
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

        int len = lps[n - 1];

        if (len > 0 && n % (n - len) == 0) {
            return true;
        }
        else {
            return false;
        }
    }
};
```

---

# KMP Dry Run 🔍

Consider:

```text
s = "ababab"
```

### Step 1: Initialize the LPS array

```cpp
vector<int> lps(n, 0);
```

Initially:

```text
LPS = [0, 0, 0, 0, 0, 0]
```

Set:

```cpp
int prefix = 0;
int suffix = 1;
```

### Step 2: Build the LPS array

| `suffix` | Comparison | Action   | Updated LPS     |
| -------: | ---------- | -------- | --------------- |
|        1 | `a != b`   | LPS is 0 | `[0,0,0,0,0,0]` |
|        2 | `a == a`   | LPS is 1 | `[0,0,1,0,0,0]` |
|        3 | `b == b`   | LPS is 2 | `[0,0,1,2,0,0]` |
|        4 | `a == a`   | LPS is 3 | `[0,0,1,2,3,0]` |
|        5 | `b == b`   | LPS is 4 | `[0,0,1,2,3,4]` |

Final LPS array:

```text
[0, 0, 1, 2, 3, 4]
```

### Step 3: Get the Last LPS Value

```cpp
int len = lps[n - 1];
```

Therefore:

```text
len = 4
n = 6
```

### Step 4: Calculate the Candidate Pattern Length

```text
n - len = 6 - 4 = 2
```

### Step 5: Check the Condition

```cpp
if (len > 0 && n % (n - len) == 0)
```

Substitute the values:

```text
4 > 0                 → true
6 % (6 - 4) == 0      → true
6 % 2 == 0            → true
```

Both conditions are true.

**Output: `true`**

The repeating substring is `"ab"`.

---

# Why Does the LPS Formula Work?

Consider:

```text
s = "abcabcabc"
```

The LPS array is:

```text
[0, 0, 0, 1, 2, 3, 4, 5, 6]
```

Therefore:

```text
n = 9
len = 6
```

The candidate pattern length is:

```text
n - len = 9 - 6 = 3
```

Check:

```text
9 % 3 == 0
```

The pattern `"abc"` repeats three times:

```text
abc + abc + abc = abcabcabc
```

Hence, the answer is `true`.

**Important:** The LPS value alone does not guarantee repetition. We must also check that `n` is divisible by `n - len`.

---

# Comparison of Both Methods

| Feature          | Brute Force                       | KMP + LPS                           |
| ---------------- | --------------------------------- | ----------------------------------- |
| Main idea        | Try every possible pattern length | Use prefix-suffix information       |
| Time Complexity  | O(n²)                             | **O(n)**                            |
| Space Complexity | O(n)                              | O(n)                                |
| Difficulty       | Easy                              | Intermediate                        |
| Best for         | Understanding the problem         | Efficient solution and KMP practice |
