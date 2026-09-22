# 📝 LeetCode 5 - Longest Palindromic Substring

### LeetCode Link

[5. Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/)

### GFG Link

[Longest Palindromic Substring](https://www.geeksforgeeks.org/problems/longest-palindrome-in-a-string1956/1)

---

# Problem Statement

Given a string `s`, find the **longest substring** of `s` that is a **palindrome**.

A **palindrome** reads the same from left to right and right to left.

### Example

```text
Input:
s = "babad"

Output:
"bab"
```

`"aba"` is also a valid answer.

Because:

```text
bab
 ↓
bab   → same from both sides
```

Another example:

```text
Input:
s = "cbbd"

Output:
"bb"
```

---

# Core Concept ⭐

## Expand Around Center

Palindrome always has a **center**.

There are **2 types** of palindromes:

### 1. Odd Length Palindrome

Example:

```text
    b
    ↓
a   b   a
↑       ↑
left   right
```

Example:

```text
"aba"
"bab"
"abcba"
```

There is **one center character**.

So:

```cpp
left = i - 1;
right = i + 1;
```

---

### 2. Even Length Palindrome

Example:

```text
a b b a
  ↑ ↑
center
```

There are **two center characters**.

So:

```cpp
left = i;
right = i + 1;
```

---

# Code

```cpp
class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();

        if (n == 0)
            return "";

        int start = 0;
        int maxLen = 1;

        for (int i = 0; i < n; i++) {

            // Odd length palindrome
            int left = i - 1;
            int right = i + 1;

            while (left >= 0 && right < n && s[left] == s[right]) {

                if (right - left + 1 > maxLen) {
                    maxLen = right - left + 1;
                    start = left;
                }

                left--;
                right++;
            }

            // Even length palindrome
            left = i;
            right = i + 1;

            while (left >= 0 && right < n && s[left] == s[right]) {

                if (right - left + 1 > maxLen) {
                    maxLen = right - left + 1;
                    start = left;
                }

                left--;
                right++;
            }
        }

        return s.substr(start, maxLen);
    }
};
```

---

## Step 1: Initialization

```cpp
int start = 0;
int maxLen = 1;
```

Initially assume:

```text
Every single character is a palindrome.
```

Example:

```text
s = "abc"

"a" → palindrome
"b" → palindrome
"c" → palindrome
```

So minimum palindrome length is `1`.

---

## Step 2: Choose Center

```cpp
for(int i = 0; i < n; i++)
```

We take every character as a possible center.

For:

```text
b a b a d
0 1 2 3 4
```

For example:

```text
i = 2
```

Then:

```text
b a [b] a d
    ↑
   center
```

---

## Step 3: Odd Length

```cpp
int left = i - 1;
int right = i + 1;
```

For:

```text
b a b a d
    ↑
    i
```

we start from:

```text
b a b a d
  ↑   ↑
 left right
```

Now compare:

```cpp
s[left] == s[right]
```

Here:

```text
s[1] = 'a'
s[3] = 'a'
```

So palindrome:

```text
"aba"
```

---

## Step 4: Expand

If characters are equal:

```cpp
left--;
right++;
```

Example:

```text
      a b a
      ↑   ↑
```

Expand:

```text
    b a b a d
    ↑       ↑
   left   right
```

Now compare:

```text
b == d
```

False.

So expansion stops.

---

## Step 5: Calculate Length

```cpp
right - left + 1
```

Why `+1`?

Example:

```text
left = 1
right = 3
```

Indexes:

```text
1  2  3
a  b  a
```

Number of elements:

```text
3 - 1 + 1 = 3
```

So:

```cpp
maxLen = right - left + 1;
```

---

## Step 6: Even Length

Now:

```cpp
left = i;
right = i + 1;
```

Suppose:

```text
s = "cbbd"

c b b d
  ↑ ↑
  i i+1
```

Check:

```text
b == b
```

Yes.

Therefore:

```text
"bb"
```

is a palindrome.

Then expand:

```text
c b b d
↑     ↑
```

Check:

```text
c != d
```

Stop.

---

# Dry Run ⭐

Take:

```text
s = "babad"
```

Indexes:

```text
  0 1 2 3 4
  b a b a d
```

Initially:

```text
start = 0
maxLen = 1
```

### i = 0

Odd:

```text
left = -1
right = 1
```

`left < 0` → stop.

Even:

```text
left = 0
right = 1
```

```text
b != a
```

Nothing.

---

### i = 1

Odd:

```text
left = 0
right = 2
```

```text
b == b
```

So:

```text
"bab"
```

Length:

```text
2 - 0 + 1 = 3
```

Current:

```text
maxLen = 3
start = 0
```

Expand:

```text
left = -1
right = 3
```

Stop.

Even:

```text
left = 1
right = 2
```

```text
a != b
```

---

### i = 2

Odd:

```text
left = 1
right = 3
```

```text
a == a
```

Palindrome:

```text
"aba"
```

Length = `3`.

But:

```text
3 > maxLen(3)
```

False.

So `"bab"` remains our stored answer.

Even:

```text
left = 2
right = 3
```

```text
b != a
```

---

### i = 3

Odd:

```text
left = 2
right = 4
```

```text
b != d
```

Even:

```text
left = 3
right = 4
```

```text
a != d
```

Nothing.

---

## Final Answer

```cpp
return s.substr(start, maxLen);
```

We have:

```text
start = 0
maxLen = 3
```

Therefore:

```cpp
s.substr(0, 3)
```

gives:

```text
"bab"
```

---

# Important: `substr()` ⭐

```cpp
s.substr(start, maxLen)
```

means:

> Start from index `start` and take `maxLen` characters.

Example:

```text
s = "babad"

index:
0 1 2 3 4
b a b a d
```

```cpp
s.substr(0, 3)
```

Output:

```text
bab
```

---

# Why Two Loops?

Actually code has:

```cpp
// Odd
while(...)

// Even
while(...)
```

Because palindrome can have:

```text
Odd:
"aba"

Even:
"abba"
```

If we only check odd:

```text
"abba"
```

would be missed.

If we only check even:

```text
"aba"
```

would be missed.

Therefore **both are compulsory**.
