
# 📝 LeetCode 3110 - Score of a String

### Leetcode Link

[LeetCode 3110 – Score of a String](https://leetcode.com/problems/score-of-a-string/?utm_source=chatgpt.com)

### GFG Link

No direct GFG equivalent is necessary for this exact problem.

---

# 📌 Problem Statement

Given a string `s`, calculate its **score**.

The score is defined as:

> The sum of the absolute differences between the ASCII values of every pair of **adjacent characters**.

### Example

```text
s = "hello"
```

Characters:

```text
h → e → l → l → o
```

ASCII values:

```text
h = 104
e = 101
l = 108
l = 108
o = 111
```

Calculate:

```text
|h - e| = |104 - 101| = 3
|e - l| = |101 - 108| = 7
|l - l| = |108 - 108| = 0
|l - o| = |108 - 111| = 3
```

Therefore:

```text
Score = 3 + 7 + 0 + 3
      = 13
```

---

# ⭐ Core Concept

The important thing to understand is:

> **Sirf adjacent characters ka difference lena hai.**

For:

```text
s = a b c d e
```

We calculate:

```text
|a-b| + |b-c| + |c-d| + |d-e|
```

We **do not** calculate:

```text
|a-c|
|a-d|
|a-e|
```

because those characters are not adjacent.

---

# 🔥 Key Observation

If string length is `n`, then there are exactly:

```text
n - 1
```

adjacent pairs.

Example:

```text
s = "abcde"

Characters:
 a   b   c   d   e
 └─┬─┘
   1st pair

     └─┬─┘
       2nd pair

         └─┬─┘
           3rd pair

             └─┬─┘
               4th pair
```

So loop starts from `i = 1`.

---

# 💻 Code

```cpp
class Solution {
public:
    int scoreOfString(string s) {

        int n = s.size();

        int score = 0;

        for(int i = 1; i < n; i++){

            score += abs(s[i - 1] - s[i]);

        }

        return score;
    }
};
```

---

# 🔍 Code Explanation

## 1. Find string length

```cpp
int n = s.size();
```

For:

```text
s = "hello"
```

we get:

```text
n = 5
```

---

## 2. Initialize score

```cpp
int score = 0;
```

Initially:

```text
score = 0
```

We'll keep adding every adjacent pair's difference.

---

# ⭐ 3. Main Loop

```cpp
for(int i = 1; i < n; i++)
```

Why `i = 1`?

Because we need:

```cpp
s[i - 1]
```

and:

```cpp
s[i]
```

At `i = 1`:

```text
s[i-1] = s[0]
s[i]   = s[1]
```

So we get the first pair.

```text
s[0] → s[1]
```

Then:

```text
i = 2
s[1] → s[2]

i = 3
s[2] → s[3]

i = 4
s[3] → s[4]
```

---

# ⭐ 4. Absolute Difference

```cpp
abs(s[i - 1] - s[i])
```

`abs()` gives the **positive difference**.

Example:

```text
'e' = 101
'l' = 108
```

Normal subtraction:

```text
101 - 108 = -7
```

But:

```cpp
abs(101 - 108)
```

gives:

```text
7
```

That's exactly what the problem wants.

---

# 🧪 Complete Dry Run

Let's take:

```text
s = "hello"
```

ASCII values:

```text
h = 104
e = 101
l = 108
l = 108
o = 111
```

Initially:

```text
score = 0
```

## 🔹 i = 1

```cpp
s[i-1] = s[0] = 'h'
s[i]   = s[1] = 'e'
```

Difference:

```text
|104 - 101|
= 3
```

Update:

```cpp
score += 3;
```

Now:

```text
score = 3
```


## 🔹 i = 2

```cpp
s[i-1] = s[1] = 'e'
s[i]   = s[2] = 'l'
```

Difference:

```text
|101 - 108|
= 7
```

Update:

```text
score = 3 + 7
      = 10
```

## 🔹 i = 3

```text
s[2] = 'l'
s[3] = 'l'
```

Difference:

```text
|108 - 108|
= 0
```

Update:

```text
score = 10 + 0
      = 10
```


## 🔹 i = 4

```text
s[3] = 'l'
s[4] = 'o'
```

Difference:

```text
|108 - 111|
= 3
```

Update:

```text
score = 10 + 3
      = 13
```


## 🔹 Loop Ends

`i = 5`

Condition:

```text
i < n
5 < 5
```

False.

So loop ends.

```cpp
return score;
```

Answer:

```text
13
```

---

# 📊 Dry Run Table

|     `i` | `s[i-1]` | `s[i]` | ASCII Difference | `score` |
| ------: | :------: | :----: | ---------------: | ------: |
| Initial |     —    |    —   |                — |     `0` |
|       1 |    `h`   |   `e`  |              `3` |     `3` |
|       2 |    `e`   |   `l`  |              `7` |    `10` |
|       3 |    `l`   |   `l`  |              `0` |    `10` |
|       4 |    `l`   |   `o`  |              `3` |    `13` |

Final:

```text
Answer = 13
```

---

# 🧠 Visual Understanding

Think of the string as a chain:

```text
h ─── e ─── l ─── l ─── o
    3      7      0      3
```

We calculate the "distance" between every neighboring character.

```text
Score = 3 + 7 + 0 + 3
      = 13
```

---

# ⚠️ Why Not Start `i = 0`?

If we write:

```cpp
for(int i = 0; i < n; i++)
```

then at `i = 0`:

```cpp
s[i-1]
```

becomes:

```cpp
s[-1]
```

❌ Invalid index.

That's why:

```cpp
for(int i = 1; i < n; i++)
```

is important.

---

# 🎯 Why Only `n-1` Iterations?

For `n` characters:

```text
n characters → n - 1 adjacent pairs
```

Example:

```text
"abcd"

a-b
b-c
c-d
```

Only 3 pairs.

```text
n = 4
pairs = 3 = n-1
```

---

# ⏱️ Time Complexity

We traverse the string once.

```cpp
for(int i = 1; i < n; i++)
```

Therefore:

> **Time Complexity = O(n)**

---

# 💾 Space Complexity

We only use:

```cpp
int n;
int score;
```

No extra data structure.

Therefore:

> **Space Complexity = O(1)**

