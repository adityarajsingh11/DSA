# 📝 LeetCode 4102 – Count Valid Substrings I

### LeetCode Link
[Count Valid Substrings I](https://leetcode.com/problems/count-valid-substrings-i/)

**Difficulty:** Medium

**Pattern:** Sliding Window + String

---

# Problem Statement

You are given a string `s` consisting only of characters `'a'`, `'b'`, and `'c'`.

A substring is called **valid** if it does not contain `"abc"` as a substring.

Return the total number of valid non-empty substrings.

**Important:** Substrings with different starting or ending indices are counted separately.

### Example 1

```cpp
Input: s = "abac"

Output: 10
```

**Explanation:**

All possible substrings:

| Substring | Valid? |
|---|---|
| a | ✅ |
| ab | ✅ |
| aba | ✅ |
| abac | ✅ |
| b | ✅ |
| ba | ✅ |
| bac | ✅ |
| a | ✅ |
| ac | ✅ |
| c | ✅ |

Total valid substrings = **10**.

### Example 2

```cpp
Input: s = "abc"

Output: 5
```

All possible substrings:

```text
a     ✅
ab    ✅
abc   ❌
b     ✅
bc    ✅
c     ✅
```

Only `"abc"` is invalid.

Answer = **5**.

---

# Core Concept ⭐

Before solving, understand the main condition.

A substring is invalid if it contains `"abc"` anywhere.

For example:

| Substring | Valid? | Reason |
|---|---|---|
| a | Yes | Does not contain abc |
| ab | Yes | Does not contain abc |
| abc | No | Contains abc |
| abca | No | Contains abc |
| aabc | No | Contains abc |
| abac | Yes | Does not contain abc |

**Important:** We are not checking whether the entire substring equals `"abc"`. We are checking whether it contains `"abc"`.

---

# Approach 1: Brute Force

### Logic

Generate every possible substring and check whether it contains `"abc"`.

If it does not contain `"abc"`, increment the count.

### Code

```cpp
class Solution {
public:
    long long countValidSubstrings(string s) {
        int n = s.length();
        long long count = 0;

        for (int i = 0; i < n; i++) {
            for (int len = 1; len <= n - i; len++) {

                string sub = s.substr(i, len);

                if (sub.find("abc") == string::npos) {
                    count++;
                }
            }
        }

        return count;
    }
};
```

### **Why `len <= n-i`?**

Because we cannot generate a substring longer than the remaining characters.

For example, `s = "abac"`:

| Starting index (`i`) | Remaining characters | Possible lengths |
|---|---:|---|
| 0 | 4 | 1, 2, 3, 4 |
| 1 | 3 | 1, 2, 3 |
| 2 | 2 | 1, 2 |
| 3 | 1 | 1 |


### Important Function: `find()`

```cpp
sub.find("abc")
```

- If `"abc"` exists, it returns its starting index.
- If `"abc"` does not exist, it returns `string::npos`.

Therefore:

```cpp
if (sub.find("abc") == string::npos)
```

means the substring is valid.

### Complexity

- **Time:** O(n³), because we generate O(n²) substrings and searching each substring can take O(n) time.
- **Space:** O(n), for the temporary substring.

This approach may give TLE for large inputs.

---

# Approach 2: Optimized – Sliding Window

This is the important approach for this problem.

### Core Idea ⭐

Instead of generating every substring, we count valid substrings ending at each index.

We maintain two pointers:

- `left` → Starting index of the current valid window.
- `right` → Ending index of the current window.

Whenever we find `"abc"`, we move `left` forward so that the current window no longer contains `"abc"`.

### Most Important Formula

For every `right` index:

\[
\boxed{\text{Valid substrings} = right-left+1}
\]

Why?

Suppose:

```text
String = abac
Index  = 0123

right = 3
left  = 0
```

All substrings ending at index 3 are:

```text
abac
bac
ac
c
```

Number of substrings:

\[
3-0+1=4
\]

All four are valid.

---

# Optimized C++ Code

```cpp
class Solution {
public:
    long long countValidSubstrings(string s) {
        int n = s.length();

        int left = 0;
        long long count = 0;

        for (int right = 0; right < n; right++) {

            // Check whether the last three characters form "abc"
            if (right >= 2 &&
                s[right - 2] == 'a' &&
                s[right - 1] == 'b' &&
                s[right] == 'c') {

                left = right - 1;
            }

            // Count valid substrings ending at right
            count += right - left + 1;
        }

        return count;
    }
};
```

---

# Understanding the Code Step by Step

### 1. Initialize variables

```cpp
int left = 0;
long long count = 0;
```

- `left = 0`: Initially, the valid window starts at index 0.
- `count = 0`: Stores the total number of valid substrings.

We use `long long` because the number of substrings can be large.

### 2. Traverse the string

```cpp
for (int right = 0; right < n; right++)
```

The `right` pointer moves from index 0 to the last index.

We consider each position as the ending index of our substrings.

### 3. Check for `"abc"`

```cpp
if (right >= 2 &&
    s[right - 2] == 'a' &&
    s[right - 1] == 'b' &&
    s[right] == 'c')
```

We check the last three characters.

For example:

```text
Index:  0  1  2
String: a  b  c
```

If these three characters form `"abc"`, the current window contains an invalid substring.

### 4. Update left pointer

```cpp
left = right - 1;
```

Suppose:

```text
Index:  0  1  2
String: a  b  c
```

The `"abc"` substring starts at index `right - 2`.

To remove `"abc"` from the window, the next possible starting position is `right - 1`.

Therefore:

```cpp
left = right - 1;
```

### 5. Count valid substrings

```cpp
count += right - left + 1;
```

This counts all valid substrings ending at the current `right` index.

---

# Detailed Dry Run

Let's take the given example:

```cpp
s = "abac";
```

Initially:

```text
String = a  b  a  c
Index  = 0  1  2  3

left  = 0
count = 0
```

### Iteration 1: right = 0

Current character:

```text
a
```

Check condition:

```cpp
right >= 2
0 >= 2  // false
```

No need to check `"abc"`.

Calculate:

```cpp
count += right - left + 1;

count += 0 - 0 + 1;
count = 1;
```

Valid substring ending at index 0:

```text
a
```

### Iteration 2: right = 1

Current character:

```text
a b
```

Check condition:

```cpp
right >= 2
1 >= 2  // false
```

No `"abc"` check needed.

Calculate:

```cpp
count += 1 - 0 + 1;
count += 2;

count = 3;
```

Valid substrings ending at index 1:

```text
ab
b
```

### Iteration 3: right = 2

Current character:

```text
a b a
```

Check the last three characters:

```text
s[0] = a
s[1] = b
s[2] = a
```

Are they `"abc"`?

```text
aba != abc
```

Condition is false.

Calculate:

```cpp
count += 2 - 0 + 1;

count += 3;
count = 6;
```

Valid substrings ending at index 2:

```text
aba
ba
a
```

### Iteration 4: right = 3

Current character:

```text
a b a c
```

Check the last three characters:

```cpp
s[1] = b
s[2] = a
s[3] = c
```

They form:

```text
bac
```

Since `"bac" != "abc"`, condition is false.

Calculate:

```cpp
count += 3 - 0 + 1;

count += 4;
count = 10;
```

Valid substrings ending at index 3:

```text
abac
bac
ac
c
```

### Final Dry Run Table

| right | Character | Last 3 characters | left | Added substrings | count |
|---:|---|---|---:|---:|---:|
| 0 | a | Not possible | 0 | 1 | 1 |
| 1 | b | Not possible | 0 | 2 | 3 |
| 2 | a | aba | 0 | 3 | 6 |
| 3 | c | bac | 0 | 4 | 10 |

**Final Answer:**

```cpp
10
```

---

# Important Dry Run: When `"abc"` Actually Occurs

Consider:

```cpp
s = "abc";
```

Initially:

```text
left = 0
count = 0
```

| right | Character | Check | left | Added substrings | count |
|---:|---|---|---:|---:|---:|
| 0 | a | No | 0 | 1 | 1 |
| 1 | b | No | 0 | 2 | 3 |
| 2 | c | `"abc"` found | 1 | 2 | 5 |

Let's understand the last iteration carefully.

At `right = 2`:

```text
Index:  0  1  2
String: a  b  c
```

Condition becomes true:

```cpp
left = right - 1;
left = 2 - 1;
left = 1;
```

Now calculate:

```cpp
count += right - left + 1;

count += 2 - 1 + 1;
count += 2;
```

The two valid substrings ending at index 2 are:

```text
bc
c
```

`abc` is excluded.

Final answer:

```cpp
5
```

---

# Why Does `left = right - 1` Work?

This is the most important concept in this problem.

Suppose:

```text
String = x a b c
Index  = 0 1 2 3
```

When `right = 3`, we find `"abc"`.

The invalid substring starts at index 1.

Therefore, any substring starting at index 0 or 1 and ending at index 3 is invalid.

Valid starting positions are now:

```text
2 and 3
```

So:

```cpp
left = right - 1;
left = 3 - 1;
left = 2;
```

This ensures that we count only valid substrings.

---

# Complexity Analysis

Let `n` be the length of the string.

| Complexity | Value | Reason |
|---|---|---|
| Time | O(n) | We traverse the string once. |
| Space | O(1) | We use only a few variables. |
