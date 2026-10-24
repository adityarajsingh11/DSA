# 📘 LeetCode 389: Find the Difference

## 🔗 Question Link

**Link:** [LeetCode 389 - Find the Difference](https://leetcode.com/problems/find-the-difference/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

You are given two strings:

* `s`
* `t`

`t` is formed by:

* Shuffling the characters of `s`
* Adding **one extra character**

Find and return that extra character.

---

# Example

```text
s = "abcd"

t = "abcde"
```

Frequency

| Character |  s |  t |
| --------- | -: | -: |
| a         |  1 |  1 |
| b         |  1 |  1 |
| c         |  1 |  1 |
| d         |  1 |  1 |
| e         |  0 |  1 |

Extra Character

```text
e
```

---

# 💡 Intuition

1. Count frequency of every character in `s`.
2. Traverse `t` and decrease the frequency.
3. If any frequency becomes **negative**, that character is extra.

---

# 📌 Algorithm

### Step 1

Create a frequency array.

```cpp
vector<int> freq(26, 0);
```

### Step 2

Count frequency of characters in `s`.

```cpp
for(int i=0;i<s.size();i++){
    freq[s[i]-'a']++;
}
```

### Step 3

Traverse `t`.

Decrease frequency.

```cpp
freq[t[i]-'a']--;
```


### Step 4

If frequency becomes negative,

```cpp
if(freq[t[i]-'a'] < 0)
    return t[i];
```

That character is the answer.

---

# Dry Run

### Input

```text
s = "abcd"

t = "abcde"
```

### Count Frequency

| Character |  a |  b |  c |  d |  e |
| --------- | -: | -: | -: | -: | -: |
| freq      |  1 |  1 |  1 |  1 |  0 |


### Traverse `t`

#### i = 0

```text
t[i] = 'a'
```

```text
freq[a] : 1 → 0
```

#### i = 1

```text
t[i] = 'b'
```

```text
freq[b] : 1 → 0
```

#### i = 2

```text
t[i] = 'c'
```

```text
freq[c] : 1 → 0
```

#### i = 3

```text
t[i] = 'd'
```

```text
freq[d] : 1 → 0
```

#### i = 4

```text
t[i] = 'e'
```

```text
freq[e] : 0 → -1
```

Since

```cpp
freq[e] < 0
```

Return

```text
'e'
```

---

# Why `freq < 0`?

Suppose

```text
s = "abcd"
```

Initially

```text
e = 0
```

When traversing `t`

```text
e appears one extra time

0

↓

-1
```

Negative means

```text
This character is present more times in t than in s.
```

Hence it is the extra character.

---

# Dry Run Table

| i | t[i] | Frequency After Decrement | Return? |
| - | ---- | ------------------------: | ------- |
| 0 | a    |                         0 | ❌       |
| 1 | b    |                         0 | ❌       |
| 2 | c    |                         0 | ❌       |
| 3 | d    |                         0 | ❌       |
| 4 | e    |                        -1 | ✅ e     |

---

## ⏱️ Time Complexity

```text
O(N)
```

One pass for `s` and one pass for `t`.


## 📦 Space Complexity

```text
O(26) = O(1)
```

Only 26 lowercase English letters.
