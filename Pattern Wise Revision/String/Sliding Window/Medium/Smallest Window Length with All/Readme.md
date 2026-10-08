# 📝 GFG - Smallest Distant Window

### GFG Link

[Smallest Distant Window](https://www.geeksforgeeks.org/problems/smallest-distant-window3132/1)

---

# Problem Statement

Given a string `s`, find the **length of the smallest substring/window that contains all the distinct characters present in the entire string**.

### Example

```text
s = "aabcbcdbca"
```

Distinct characters in the complete string:

```text
a, b, c, d
```

Smallest window containing all four:

```text
"dbca"
```

Length:

```text
4
```

So answer = **4**

---

# Core Concept ⭐

This problem uses:

> **Sliding Window + Two Pointers + Frequency Array**

Main idea:

```text
Complete String
      ↓
Find total number of distinct characters
      ↓
Use Sliding Window
      ↓
Expand → until all distinct characters are present
      ↓
Shrink → while window still contains all
      ↓
Find minimum length
```

---

# 1. Find Total Distinct Characters

Your first loop:

```cpp
vector<int> count(256,0);
int first = 0;
int diff = 0;

while(first < s.size()) {

    if(count[s[first]] == 0) {
        diff++;
    }

    count[s[first]]++;
    first++;
}
```

Here `diff` stores:

> **Total number of different characters present in the complete string.**

For:

```text
s = "aabcbcdbca"
```

Initially:

```text
diff = 0
```

Process:

```text
a → diff = 1
a → diff = 1
b → diff = 2
c → diff = 3
b → diff = 3
c → diff = 3
d → diff = 4
b → diff = 4
c → diff = 4
a → diff = 4
```

Therefore:

```text
diff = 4
```

---

# 2. Reset Frequency Array

After finding the total distinct characters:

```cpp
for(int i=0; i<256; i++) {
    count[i] = 0;
}

first = 0;
```

Why?

Because now we are going to use `count` for the **current sliding window**.

So:

```text
First count → complete string ke distinct characters
Second count → current window ke characters
```

---

# 3. Expand the Window

```cpp
while(second < s.size()) {

    while(diff && second < s.size()) {

        if(count[s[second]] == 0)
            diff--;

        count[s[second]]++;
        second++;
    }
```

The important condition is:

```cpp
while(diff)
```

As long as:

```text
diff > 0
```

it means:

> Current window still doesn't contain all required distinct characters.

So we keep increasing `second`.

---

# 4. Why `diff--`?

Suppose:

```text
Required distinct = {a,b,c,d}
```

and current window gets:

```text
a
```

Before adding `a`:

```text
count[a] = 0
```

Therefore `a` is appearing in the window for the **first time**.

So:

```cpp
diff--;
```

Example:

```text
Before:
diff = 4

Add a:
diff = 3

Add b:
diff = 2

Add c:
diff = 1

Add d:
diff = 0
```

Now:

```text
diff == 0
```

means:

> 🎯 Current window contains **all distinct characters**.

---

# 5. Calculate Window Length

```cpp
len = min(len, second-first);
```

Why `second-first`?

Because `second` points to the **next position to be added**, so the current window is:

```text
[first ........ second-1]
```

Therefore:

```text
Window Length = second - first
```

---

# 6. Shrink the Window

Now comes the most important part:

```cpp
while(diff != 1) {

    len = min(len,second-first);

    count[s[first]]--;

    if(count[s[first]] == 0)
        diff++;

    first++;
}
```

Since currently:

```text
diff = 0
```

we want to remove characters from the left and make the window smaller.

But we must make sure that we **don't remove the last occurrence of a required character**.

Suppose:

```text
window = "dbca"
```

and we remove `d`.

Then:

```text
count[d] = 0
```

Now `d` is missing from the window.

So:

```cpp
diff++;
```

and:

```text
diff = 1
```

Now the window is no longer valid.

Therefore shrinking stops.

---

# 🔥 Important Meaning of `diff`

This is the most important thing to remember:

```text
diff > 0
     ↓
Some distinct characters are missing

diff = 0
     ↓
All distinct characters are present
     ↓
Valid window

diff = 1
     ↓
We removed one required character
     ↓
Window became invalid
     ↓
Stop shrinking
```

---

# Code

```cpp
class Solution {
public:
    int findSubString(string& s) {

        vector<int> count(256, 0);

        int first = 0, second = 0;
        int diff = 0;
        int len = s.size();

        // Find total number of distinct characters
        while(first < s.size()) {

            if(count[s[first]] == 0) {
                diff++;
            }

            count[s[first]]++;
            first++;
        }

        // Reset count for sliding window
        for(int i = 0; i < 256; i++) {
            count[i] = 0;
        }

        first = 0;

        // Sliding Window
        while(second < s.size()) {

            // Expand window until all distinct characters are found
            while(diff && second < s.size()) {

                if(count[s[second]] == 0)
                    diff--;

                count[s[second]]++;
                second++;
            }

            len = min(len, second - first);

            // Shrink window
            while(diff != 1) {

                len = min(len, second - first);

                count[s[first]]--;

                if(count[s[first]] == 0)
                    diff++;

                first++;
            }
        }

        return len;
    }
};
```

---

# 🔍 Dry Run

Take:

```text
s = "aabcbcdbca"
```

Distinct characters:

```text
{a,b,c,d}
```

So:

```text
diff = 4
```

---

## Expand

Start:

```text
first = 0
second = 0
diff = 4
```

### Add `a`

```text
window = "a"
diff = 3
```

### Add `a`

```text
window = "aa"
diff = 3
```

`a` already exists in window, so `diff` doesn't decrease.

### Add `b`

```text
window = "aab"
diff = 2
```

### Add `c`

```text
window = "aabc"
diff = 1
```

### Add `b`

```text
window = "aabcb"
diff = 1
```

### Add `c`

```text
window = "aabcbc"
diff = 1
```

### Add `d`

```text
window = "aabcbcd"
diff = 0
```

Now all distinct characters are present.

```text
window = "aabcbcd"
length = 7
```

---

# 🔽 Now Shrink

Remove from left.

### Remove first `a`

```text
window = "abcbcd"
```

`a` still exists.

```text
diff = 0
length = 6
```

### Remove second `a`

Now `a` completely disappears.

```text
window = "bcbcd"
```

```text
count[a] = 0
diff = 1
```

Window is invalid now.

So shrinking stops.

Current minimum:

```text
len = 5
```

---

## Continue Expanding

Add next characters and repeat the same process.

Eventually we get:

```text
"dbca"
```

which contains:

```text
d ✓
b ✓
c ✓
a ✓
```

Length:

```text
4
```

No valid window can be smaller than 4 because we need four different characters.

Therefore:

```text
Answer = 4
```

---

# 🧠 Why Two `while` Loops?

This is the main Sliding Window concept.

```cpp
while(diff && second < s.size())
```

### First while → EXPAND

```text
second →
```

Window ko bada karo until all distinct characters mil jaaye.

---

```cpp
while(diff != 1)
```

### Second while → SHRINK

```text
← first
```

Window ko chhota karo while it is still valid.

---

So the pattern is:

```text
             Sliding Window
                   │
          ┌────────┴────────┐
          ↓                 ↓
       Expand             Shrink
      second++            first++
          │                 │
          ↓                 ↓
     diff → 0         diff → 1
          │                 │
     Valid Window      Invalid Window
          │
          ↓
      min length
```

---

# ⭐ Pattern Recognition

Whenever question says:

> **"Smallest/Longest substring containing all distinct characters"**

Think:

```text
Sliding Window
  +
Two Pointers
  +
Frequency Array / HashMap
```

For this particular problem:

```text
First step:
Find total distinct characters

Second step:
Sliding Window

Third step:
Expand until all distinct

Fourth step:
Shrink to minimum
```

---

### Complexity

* **Time:** `O(n)` — both pointers move only forward.
* **Space:** `O(1)` — fixed `256`-size frequency array.

