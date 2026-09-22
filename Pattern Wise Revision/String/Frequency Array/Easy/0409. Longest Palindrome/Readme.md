# 📝 LeetCode 409 - Longest Palindrome

### LeetCode Link

[409. Longest Palindrome](https://leetcode.com/problems/longest-palindrome/)

### GFG Link

❌ No exact GFG equivalent found.

---

# Problem Statement

Given a string `s` containing uppercase and lowercase English letters, return the **length of the longest palindrome** that can be built using the characters of `s`.

Important:

* Uppercase and lowercase are **different characters**.
* We can rearrange the characters.
* We only need the **maximum possible length**.

### Example

```text
s = "abccccdd"
```

Frequencies:

```text
a → 1
b → 1
c → 4
d → 2
```

We can make:

```text
dccaccd
```

Length:

```text
7
```

So answer:

```text
7
```

---

# Core Concept ⭐

A palindrome has this structure:

```text
same characters | middle | same characters
```

Example:

```text
d c c a c c d
↑ ↑ ↑   ↑ ↑ ↑
```

For every character:

### Even frequency

We can use the **whole frequency**.

```text
c = 4

cc | cc
→ use all 4
```

### Odd frequency

Suppose:

```text
a = 3
```

We can use:

```text
a a
```

and leave one `a` for the **middle**.

```text
aa + a + aa
```

So:

```text
odd frequency → frequency - 1
```

And if **at least one odd-frequency character exists**, we can put **one odd character in the center**.

That's why:

```cpp
return count + odd;
```

---

# Your Code

```cpp
class Solution {
public:
    int longestPalindrome(string s) {

        vector<int> lower(26, 0);
        vector<int> upper(26, 0);

        for(int i = 0; i < s.size(); i++) {

            if(s[i] >= 'a')
                lower[s[i] - 'a']++;

            else
                upper[s[i] - 'A']++;
        }

        int count = 0;
        bool odd = 0;

        for(int i = 0; i < 26; i++) {

            // Lowercase
            if(lower[i] % 2 == 0) {
                count += lower[i];
            }
            else {
                count += lower[i] - 1;
                odd = 1;
            }

            // Uppercase
            if(upper[i] % 2 == 0) {
                count += upper[i];
            }
            else {
                count += upper[i] - 1;
                odd = 1;
            }
        }

        return count + odd;
    }
};
```

---

# Why Two Arrays? ⭐

Because:

```text
'A' != 'a'
```

Uppercase and lowercase are different characters.

So you maintain:

```text
lower[26] → a-z
upper[26] → A-Z
```

For example:

```text
a → lower[0]
b → lower[1]

A → upper[0]
B → upper[1]
```

---

# Step 1 — Count Frequencies

```cpp
if(s[i] >= 'a')
    lower[s[i] - 'a']++;
else
    upper[s[i] - 'A']++;
```

Example:

```text
s = "Aaabb"
```

Frequency:

```text
lower:
a → 2
b → 2

upper:
A → 1
```

---

# Step 2 — Process Even Frequencies

If:

```text
frequency = 4
```

We can use all 4:

```text
2 on left + 2 on right

xx xx
```

So:

```cpp
count += lower[i];
```

---

# Step 3 — Process Odd Frequencies

Suppose:

```text
frequency = 5
```

We cannot use all 5 on the two sides.

We use:

```text
4
```

and keep:

```text
1
```

for the center.

So:

```cpp
count += lower[i] - 1;
odd = 1;
```

---

# Important Point ⭐

We may have **many odd frequencies**, but we can use only **ONE** extra character in the center.

Example:

```text
a = 3
b = 3
c = 1
```

We can use:

```text
a → 2
b → 2
c → 1 as center
```

Total:

```text
2 + 2 + 1 = 5
```

We cannot use:

```text
3 + 3 + 1 = 7
```

because the two sides of a palindrome must contain matching pairs.

Therefore:

```cpp
bool odd
```

only tells us:

> **At least one odd frequency exists.**

---

# Dry Run

### Example

```text
s = "abccccdd"
```

Frequencies:

```text
a = 1
b = 1
c = 4
d = 2
```

### Process

| Character | Frequency | Contribution |
| --------- | --------: | -----------: |
| a         |         1 |      0 + odd |
| b         |         1 |      0 + odd |
| c         |         4 |            4 |
| d         |         2 |            2 |

Therefore:

```text
count = 6
odd = 1
```

Final:

```cpp
count + odd
= 6 + 1
= 7
```

Answer:

```text
7 ✅
```

Possible palindrome:

```text
d c c a c c d
```

---

# Why `count + odd`?

Suppose:

```text
count = 10
```

and at least one odd frequency exists.

We can place one leftover character in the middle:

```text
XXXXX Y XXXXX
     ↑
   center
```

Therefore:

```text
10 + 1 = 11
```

If there is **no odd frequency**:

```text
odd = 0
```

so:

```text
count + 0
```

remains unchanged.

---

# Important Correction / Assumption

Your condition:

```cpp
if(s[i] >= 'a')
```

works because LeetCode 409 guarantees **English letters only** (`A-Z` and `a-z`).

For general strings containing digits/special characters, this condition would not be sufficient. You would need proper character classification.

---

# Complexity

Let `n = s.size()`.

### Time

```text
O(n + 26)
= O(n)
```

### Space

```text
O(26 + 26)
= O(1)
```

Because the two arrays always have fixed size 26.
