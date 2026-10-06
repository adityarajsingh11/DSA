# 📝 GFG - Count Group Occurrences

### GFG Link

[Count the Characters](https://www.geeksforgeeks.org/problems/count-the-characters1821/1)

---

# Problem Statement

Given a string `S` and an integer `N`, count the number of **characters that have exactly `N` occurrences**.

### Important Condition ⭐

If the same character appears **consecutively**, the complete consecutive group is counted as **1 occurrence**.

For example:

```text
S = "aaabbccaa"
```

Groups are:

```text
aaa | bb | cc | aa
```

For character `a`:

```text
aaa → 1 occurrence
aa  → 1 occurrence

Total = 2 occurrences
```

So we count **groups**, not individual characters.

---

# Example

```text
Input:
S = "abc"
N = 1
```

Groups:

```text
a | b | c
```

Occurrences:

```text
a → 1
b → 1
c → 1
```

Therefore:

```text
Output = 3
```

---

# Core Concept ⭐

## Character Frequency + Consecutive Group Detection

Normally frequency counting would be:

```cpp
freq[S[i]]++;
```

for every character.

But here that would be wrong.

Because:

```text
"aaabb"
```

should be counted as:

```text
aaa → 1 occurrence of a
bb  → 1 occurrence of b
```

not:

```text
a → 3
b → 2
```

So we increase frequency **only when a new group starts**.

---

# Main Condition ⭐

```cpp
if(i == 0 || S[i] != S[i-1])
```

This means:

### First character

```cpp
i == 0
```

It is always the beginning of a group.

### Different from previous character

```cpp
S[i] != S[i-1]
```

A new group has started.

---

# Example Diagram

For:

```text
S = "aaabbcaa"
```

```text
Index:   0  1  2  3  4  5  6  7
         ↓  ↓  ↓  ↓  ↓  ↓  ↓  ↓

String:  a  a  a  b  b  c  a  a
         │        │     │  │
         ↓        ↓     ↓  ↓
       New       New   New New
       group     group group group
```

Groups:

```text
aaa | bb | c | aa
```

Only these positions increase frequency:

```text
i = 0 → a
i = 3 → b
i = 5 → c
i = 6 → a
```

Therefore:

```text
a → 2 groups
b → 1 group
c → 1 group
```

---

# ASCII + Vector Concept ⭐

Your code uses:

```cpp
vector<int> freq(256, 0);
```

So ASCII value is used as the **index**.

For example:

```text
'a' = 97
'b' = 98
'c' = 99
```

If:

```cpp
freq['a']++;
```

internally it means:

```cpp
freq[97]++;
```

### Diagram

```text
             freq vector
        ┌─────────────────────┐
Index   │ ... 97  98  99 ... │
        │      ↓   ↓   ↓      │
Value   │ ...  2   1   1 ... │
        └─────────────────────┘
                a   b   c
```

So:

```text
freq[97] = 2  → a has 2 groups
freq[98] = 1  → b has 1 group
freq[99] = 1  → c has 1 group
```

---

# Code

```cpp
class Solution {
public:
    int getCount(string S, int N) {

        vector<int> freq(256, 0);

        // Count each consecutive group
        for(int i = 0; i < S.size(); i++) {

            if(i == 0 || S[i] != S[i-1]) {
                freq[S[i]]++;
            }
        }

        int ans = 0;

        // Count characters having N groups
        for(int i = 0; i < 256; i++) {

            if(freq[i] == N)
                ans++;
        }

        return ans;
    }
};
```

---

# Code Explanation

## 1. Frequency Array

```cpp
vector<int> freq(256, 0);
```

Initially:

```text
All ASCII character frequencies = 0
```

## 2. Traverse String

```cpp
for(int i = 0; i < S.size(); i++)
```

We check every character.


## 3. Detect New Group ⭐

```cpp
if(i == 0 || S[i] != S[i-1])
```

Example:

```text
S = "aaabb"
```

### `i = 0`

```text
a
```

First character → new group.

```text
freq[a]++
```

### `i = 1`

```text
a == a
```

Same group → don't count.

### `i = 2`

```text
a == a
```

Same group → don't count.

### `i = 3`

```text
b != a
```

New group → count.

### `i = 4`

```text
b == b
```

Same group → don't count.

Therefore:

```text
a → 1 group
b → 1 group
```

---

# Dry Run

### Input

```text
S = "aaabbcaa"
N = 2
```

String:

```text
a a a b b c a a
0 1 2 3 4 5 6 7
```

| `i` | `S[i]` | Previous | New Group? | `freq` update |
| --: | :----: | :------: | :--------: | :------------ |
|   0 |    a   |     —    |      ✅     | a = 1         |
|   1 |    a   |     a    |      ❌     | —             |
|   2 |    a   |     a    |      ❌     | —             |
|   3 |    b   |     a    |      ✅     | b = 1         |
|   4 |    b   |     b    |      ❌     | —             |
|   5 |    c   |     b    |      ✅     | c = 1         |
|   6 |    a   |     c    |      ✅     | a = 2         |
|   7 |    a   |     a    |      ❌     | —             |

Final:

```text
a → 2
b → 1
c → 1
```

We need:

```text
N = 2
```

Only `a` has exactly 2 groups.

Therefore:

```text
Answer = 1
```

---

# Why We Don't Count Every Character? ⭐

Suppose:

```text
S = "aaabbb"
```

Normal frequency:

```text
a = 3
b = 3
```

But this problem asks for **group occurrences**:

```text
aaa | bbb
```

Therefore:

```text
a = 1 group
b = 1 group
```

This is the most important point of the problem.

---

# Complexity

Let `n = S.size()`.

**Time Complexity:** `O(n + 256)` → **O(n)**

**Space Complexity:** `O(256)` → **O(1)**

