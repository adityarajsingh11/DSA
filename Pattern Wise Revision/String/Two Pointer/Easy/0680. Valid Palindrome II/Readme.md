# 📝 LeetCode 680 - Valid Palindrome II

### LeetCode Link

[680. Valid Palindrome II](https://leetcode.com/problems/valid-palindrome-ii/)

### GFG Link

❌ No exact GFG equivalent found.

---

# Problem Statement

Given a string `s`, determine whether it can become a **palindrome after deleting at most one character**.

### Example

```text
s = "abca"
```

```text
a b c a
↑     ↑
same  same
```

`b` and `c` don't match.

We can delete either:

```text
Delete 'b' → "aca" → Palindrome ✅
```

or

```text
Delete 'c' → "aba" → Palindrome ✅
```

So answer = `true`.

---

# Core Concept ⭐

### Two Pointers + At Most One Deletion

Use two pointers:

```text
start →              ← end
   a   b   c   a
```

Normally:

```cpp
if(s[start] == s[end])
```

Move both pointers:

```text
start++;
end--;
```

### What if characters don't match?

Example:

```text
a b c a
↑     ↑
```

`b != c`

We have **only one deletion allowed**, so there are only **2 possibilities**:

### Option 1: Delete left character

```text
a b c a
  ↑
 delete b

a c a
```

Check:

```cpp
isPalindrome(s, start + 1, end)
```

### Option 2: Delete right character

```text
a b c a
    ↑
  delete c

a b a
```

Check:

```cpp
isPalindrome(s, start, end - 1)
```

So:

```cpp
return isPalindrome(s, start + 1, end) ||
       isPalindrome(s, start, end - 1);
```

---

# Code

```cpp
class Solution {
public:

    // Check whether s[l...r] is palindrome
    bool isPalindrome(string &s, int l, int r) {

        while (l < r) {

            if (s[l] != s[r])
                return false;

            l++;
            r--;
        }

        return true;
    }

    bool validPalindrome(string s) {

        int start = 0;
        int end = s.size() - 1;

        while (start < end) {

            if (s[start] == s[end]) {
                start++;
                end--;
            }
            else {

                // Delete either left or right character
                return isPalindrome(s, start + 1, end) ||
                       isPalindrome(s, start, end - 1);
            }
        }

        return true;
    }
};
```

---

# Concept-by-Concept Explanation

### 1. Start from both ends

```cpp
int start = 0;
int end = s.size() - 1;
```

Example:

```text
a b c a
↑     ↑
start end
```

---

### 2. If both characters are same

```cpp
if(s[start] == s[end])
```

Then no problem.

```cpp
start++;
end--;
```

Example:

```text
a b c a
↑     ↑

a == a

  b c
  ↑ ↑
```

---

### 3. If characters are different

Suppose:

```text
a b c a
  ↑ ↑
  b c
```

`b != c`

We can delete **only one character**.

Therefore:

```text
Delete left  → check s[start+1 ... end]

OR

Delete right → check s[start ... end-1]
```

---

# Dry Run

### Example

```text
s = "abca"
```

Initial:

```text
start = 0
end = 3

a b c a
↑     ↑
```

### Step 1

```text
s[0] == s[3]
a == a
```

Move:

```text
start = 1
end = 2

a b c a
  ↑ ↑
```

### Step 2

```text
s[1] != s[2]

b != c
```

Now two choices:

### Choice 1 — Delete `b`

```text
a b c a
  X

a c a
```

Check:

```cpp
isPalindrome(s, 2, 2)
```

Only `c` remains → palindrome ✅

Therefore:

```cpp
true || ...
```

Answer:

```text
true
```

---

# Another Example

```text
s = "abc"
```

```text
a b c
↑   ↑

a != c
```

Two choices:

```text
Delete a → "bc" → not palindrome ❌

Delete c → "ab" → not palindrome ❌
```

Therefore:

```text
false
```

---

# Why do we need `isPalindrome()`?

Because after finding the **first mismatch**, we don't know which character should be removed.

```text
Mismatch:
s[start] != s[end]

       ↓

Delete start OR delete end
       ↓
Check both possibilities
```

The helper function checks whether the remaining portion is a palindrome.

---

# Complexity

### Time

```text
O(n)
```

Although we call `isPalindrome()` twice in the worst case, each check is at most `O(n)`.

So overall:

```text
O(n)
```

### Space

```text
O(1)
```

Only pointers are used; no extra array/string is created.
