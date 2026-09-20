# 📝 GFG - String Rotated by 2 Places

### GFG Link

[String Rotated by 2 Places](https://www.geeksforgeeks.org/problems/check-if-string-is-rotated-by-two-places-1587115620/1)

### LeetCode Link

❌ No exact LeetCode equivalent.

---

# Problem Statement

Given two strings `s1` and `s2`, check whether `s2` is obtained by rotating `s1` **exactly 2 places** in either direction:

1. **Clockwise / Right rotation by 2**
2. **Anti-clockwise / Left rotation by 2**

### Example

```text
s1 = "amazon"
```

### Clockwise / Right rotation by 2

```text
amazon
    ↑↑
    on

on + amaz
↓
onamaz
```

```text
"amazon" → "onamaz"
```

### Anti-clockwise / Left rotation by 2

```text
amazon
↑↑
am
```

```text
am + azon
↓
azonam
```

```text
"amazon" → "azonam"
```

So:

```text
s2 = "onamaz"  → true
s2 = "azonam"  → true
```

---

# Core Concept ⭐

There are **two ways** to solve this problem.

### Method 1 — Actually rotate the string

```text
Original
   ↓
Make two copies
   ↓
Right rotate copy by 2
   ↓
Left rotate copy by 2
   ↓
Compare with s2
```

### Method 2 — Direct Index Formula

Instead of physically rotating:

```text
Left rotation by 2:
s1[(i + 2) % n]

Right rotation by 2:
s1[(i - 2 + n) % n]
```

This directly calculates where each character should come from.

---

# Method 1 — Manual Rotation ⭐

Your first solution uses helper functions.

## Code

```cpp
class Solution {
public:

    void rotateClockwise(string &s) {

        char c = s[s.size() - 1];

        int index = s.size() - 2;

        while(index >= 0) {
            s[index + 1] = s[index];
            index--;
        }

        s[0] = c;
    }

    void rotateantiClockwise(string &s) {

        char c = s[0];

        int index = 1;

        while(index < s.size()) {
            s[index - 1] = s[index];
            index++;
        }

        s[s.size() - 1] = c;
    }

    bool isRotated(string& s1, string& s2) {

        string clockwise = s1;
        string anticlockwise = s1;

        // Right rotate by 2
        rotateClockwise(clockwise);
        rotateClockwise(clockwise);

        if(clockwise == s2)
            return true;

        // Left rotate by 2
        rotateantiClockwise(anticlockwise);
        rotateantiClockwise(anticlockwise);

        if(anticlockwise == s2)
            return true;

        return false;
    }
};
```

---

# Method 1 Explanation

### Right Rotation

Suppose:

```text
s = "abcd"
```

One right rotation:

```text
abcd
   ↓
dabc
```

The last character comes to the front.

```text
Before:
a b c d

After:
d a b c
```

Your code:

```cpp
char c = s[s.size()-1];
```

stores `d`.

Then:

```cpp
while(index >= 0) {
    s[index+1] = s[index];
    index--;
}
```

shifts all characters one position right.

Finally:

```cpp
s[0] = c;
```

puts `d` at the beginning.

---

### Left Rotation

For:

```text
abcd
```

One left rotation:

```text
abcd
 ↓
bcda
```

The first character moves to the end.

```text
Before:
a b c d

After:
b c d a
```

Your code:

```cpp
char c = s[0];
```

stores the first character.

Then:

```cpp
s[index-1] = s[index];
```

shifts everything left.

Finally:

```cpp
s[s.size()-1] = c;
```

puts the first character at the end.

---

# Why Rotate Twice?

The problem specifically says **2 places**.

So:

```cpp
rotateClockwise(clockwise);
rotateClockwise(clockwise);
```

means:

```text
Original
   ↓ 1 rotation
After 1
   ↓ 2nd rotation
After 2
```

Same for anti-clockwise.

---

# Method 1 Dry Run

```text
s1 = "amazon"
```

### Clockwise

First rotation:

```text
amazon
     ↓
namazo
```

Second rotation:

```text
namazo
     ↓
onamaz
```

Therefore:

```text
clockwise = "onamaz"
```

If:

```text
s2 = "onamaz"
```

then:

```text
clockwise == s2
```

So answer:

```text
true ✅
```

---

# Method 2 — Direct Index Formula ⭐⭐

Your second solution doesn't actually rotate the string.

Instead, it directly calculates the required characters.

```cpp
class Solution {
public:
    bool isRotated(string s1, string s2) {

        int n = s1.size();

        if(n != s2.size())
            return false;

        if(n < 2)
            return s1 == s2;

        // Left rotate by 2
        string left = "";

        for(int i = 0; i < n; i++) {
            left += s1[(i + 2) % n];
        }

        // Right rotate by 2
        string right = "";

        for(int i = 0; i < n; i++) {
            right += s1[(i - 2 + n) % n];
        }

        return (s2 == left || s2 == right);
    }
};
```

---

# Understanding `(i + 2) % n`

For left rotation:

```text
s1 = "abcdef"
n = 6
```

We want:

```text
abcdef
  ↓ left rotate 2
cdefab
```

Index mapping:

```text
i       0 1 2 3 4 5
i+2     2 3 4 5 6 7
%6      2 3 4 5 0 1
```

Therefore:

```text
s1[2] → c
s1[3] → d
s1[4] → e
s1[5] → f
s1[0] → a
s1[1] → b
```

Result:

```text
"cdefab"
```

So:

```cpp
s1[(i + 2) % n]
```

means **left rotate by 2**.

---

# Understanding `(i - 2 + n) % n`

For right rotation:

```text
s1 = "abcdef"
```

Expected:

```text
efabcd
```

For `i = 0`:

```text
(0 - 2 + 6) % 6
= 4
```

So:

```text
s1[4] = e
```

For `i = 1`:

```text
(1 - 2 + 6) % 6
= 5
```

So:

```text
s1[5] = f
```

Then:

```text
i = 2 → index 0 → a
i = 3 → index 1 → b
i = 4 → index 2 → c
i = 5 → index 3 → d
```

Result:

```text
"efabcd"
```

Therefore:

```cpp
s1[(i - 2 + n) % n]
```

means **right rotate by 2**.

---

# Why `+ n`?

This is important.

Suppose:

```cpp
i = 0
```

Then:

```text
i - 2 = -2
```

Negative index is invalid.

So we do:

```text
i - 2 + n
```

For `n = 6`:

```text
0 - 2 + 6 = 4
```

Then:

```text
4 % 6 = 4
```

So:

```cpp
(i - 2 + n) % n
```

keeps the index valid.

---

# Method 1 vs Method 2

| Feature            | Method 1         | Method 2            |
| ------------------ | ---------------- | ------------------- |
| Approach           | Actually rotates | Directly calculates |
| Helper functions   | Yes              | No                  |
| Easy to understand | ⭐⭐⭐⭐⭐            | ⭐⭐⭐⭐                |
| Uses shifting      | Yes              | No                  |
| Time               | O(n)             | O(n)                |
| Extra space        | O(n)             | O(n)                |
| Main concept       | Rotation         | Modular indexing    |

Both are **O(n)** because we only deal with the string a constant number of times.

---

# Important Edge Case

You should check:

```cpp
if(n != s2.size())
    return false;
```

Because rotation never changes the length.

For example:

```text
s1 = "abcd"
s2 = "abc"
```

Impossible.

Also:

```cpp
if(n < 2)
    return s1 == s2;
```

handles very small strings.

---
---
---

# Method 3 

```cpp
class Solution {
public:
    bool isRotated(string s1, string s2) {

        if(s1.length() != s2.length())
            return false;

        if(s1.length() < 2)
            return s1 == s2;

        // Left rotation by 2 (anti-clockwise)
        string leftRot = s1.substr(2) + s1.substr(0, 2);

        // Right rotation by 2 (clockwise)
        string rightRot =
            s1.substr(s1.length() - 2) +
            s1.substr(0, s1.length() - 2);

        return (s2 == leftRot || s2 == rightRot);
    }
};
```

### How it works

For:

```text
s1 = "amazon"
```

**Left/anti-clockwise by 2:**

```text
amazon
↑↑
am

azon + am
   ↓
azonam
```

```cpp
s1.substr(2) + s1.substr(0, 2)
```

gives:

```text
"azon" + "am" = "azonam"
```

**Right/clockwise by 2:**

```text
amazon
    ↑↑
    on

on + amaz
   ↓
onamaz
```

```cpp
s1.substr(n-2) + s1.substr(0,n-2)
```

gives:

```text
"on" + "amaz" = "onamaz"
```

### Complexity

Let `n = s1.length()`:

* **Time:** `O(n)`
* **Space:** `O(n)`

Because `substr()` creates new strings.

### ⭐ This gives you 3 valid approaches

```text
Method 1 → Manual rotation using shifting
Method 2 → Index formula using %
Method 3 → substr() ⭐ Cleanest/easiest
```

For an interview, **your `substr()` solution is very easy to explain and perfectly valid.**
