# 📝 LeetCode 3 - Longest Substring Without Repeating Characters

### LeetCode Link
[3. Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/)

### GFG Link
[Longest Substring with Distinct Characters](https://www.geeksforgeeks.org/problems/longest-distinct-characters-in-string5848/1)

---



# Problem Statement

Given a string `s`, find the length of the **longest substring** that contains **no repeating characters**.

### Important ⭐

**Substring = continuous part of the string.**

Example:

```text
s = "abcabcbb"
```

Possible substrings without repeating characters:

```text
"abc" → length 3
```

Longest:

```text
"abc"
```

Therefore:

```text
Answer = 3
```

---

# Core Concept ⭐

## Sliding Window + Two Pointers + Frequency Array

We maintain a window:

```text
[first ........ second]
```

where all characters are currently **unique**.

We use:

```cpp
vector<bool> count(256, 0);
```

It tells us whether a character is currently present inside our window.

```text
0 → character is not present
1 → character is present
```

---

# Two Pointers

```cpp
int first = 0;
int second = 0;
```

Think:

```text
first
 ↓
[a b c a b c]  // Initially 
 ↑
second
```

- `first` → left side of window
- `second` → right side of window

We keep moving `second` forward.

If a duplicate is found, move `first` forward until the duplicate is removed.

---

# Main Idea ⭐

There are two situations.

### Case 1: Current character is NOT repeated

```cpp
count[s[second]] == 0
```

Simply add it:

```cpp
count[s[second]] = 1;
```

Then calculate window length:

```cpp
second - first + 1
```


### Case 2: Current character is repeated

```cpp
count[s[second]] == 1
```

The current window already contains this character.

So we move `first`:

```cpp
while(count[s[second]]) {
    count[s[first]] = 0;
    first++;
}
```

We keep removing characters from the left until the duplicate is removed.

Then:

```cpp
count[s[second]] = 1;
```

Now the window again contains unique characters.

---

# Code

```cpp
class Solution {
public:
    int lengthOfLongestSubstring(string s) {

        vector<bool> count(256, 0);

        int first = 0, second = 0;
        int len = 0;

        while(second < s.size()) {

            // If current character is repeated
            while(count[s[second]]) {
                count[s[first]] = 0;
                first++;
            }

            // Add current character
            count[s[second]] = 1;

            // Update maximum length
            len = max(len, second - first + 1);

            second++;
        }

        return len;
    }
};
```

---

# Code Explanation

## 1. Frequency / Presence Array

```cpp
vector<bool> count(256, 0);
```

We use ASCII values as indexes.

For example:

```text
'a' = 97
'b' = 98
'c' = 99
```

So:

```cpp
count['a']
```

internally means:

```cpp
count[97]
```

### Meaning

```text
count[97] = 1
      ↓
'a' is present in current window
```



## 2. Two Pointers

```cpp
int first = 0, second = 0;
```

Initially:

```text
s = "abcabcbb"

     first
       ↓
       a b c a b c b b
       ↑
     second
```

Both start at index `0`.


## 3. Outer While

```cpp
while(second < s.size())
```

`second` moves through the complete string.

It is responsible for **expanding the window**.


## 4. Duplicate Check ⭐

```cpp
while(count[s[second]])
```

Suppose:

```text
Current window = "abc"
second points to 'a'
```

Since `a` is already inside the window:

```text
count['a'] = 1
```

Condition becomes:

```cpp
while(1)
```

So we need to shrink the window.


## 5. Remove From Left

```cpp
count[s[first]] = 0;
first++;
```

We remove the character at `first`.

Example:

```text
Window:

a b c
↑
first

Current character = a
```

Remove:

```text
a
```

Then:

```text
first++
```

Window becomes:

```text
b c
```

Now `a` is no longer present.


## 6. Add Current Character

After duplicate is removed:

```cpp
count[s[second]] = 1;
```

Now current character can safely enter the window.

## 7. Calculate Window Length

```cpp
len = max(len, second - first + 1);
```

Why `+1`?

Because both `first` and `second` are included.

Example:

```text
first = 2
second = 4
```

Indexes:

```text
2  3  4
```

Number of elements:

```text
4 - 2 + 1 = 3
```

---

# Dry Run ⭐

Example:

```text
s = "abcabcbb"
```

### Initial

```text
first = 0
second = 0
len = 0
```


### Step 1 — `second = 0`

```text
a b c a b c b b
↑
first,second
```

`a` present nahi hai.

```cpp
count['a'] = 1;
```

Window:

```text
[a]
```

Length:

```text
0 - 0 + 1 = 1
```

`len = 1`

### Step 2 — `second = 1`

Character = `b`

```text
a b c a b c b b
↑ ↑
F S
```

`b` duplicate nahi hai.

Window:

```text
[a b]
```

Length = `2`

`len = 2`

### Step 3 — `second = 2`

Character = `c`

```text
a b c a b c b b
↑   ↑
F   S
```

No duplicate.

Window:

```text
[a b c]
```

Length = `3`

`len = 3`

### Step 4 — `second = 3`

Character = `a`

```text
a b c a b c b b
↑     ↑
F     S
```

`count['a'] == 1` ❌ duplicate!

So inner `while` chalega.

#### Remove `s[first] = a`

```cpp
count['a'] = 0;
first++;
```

Now:

```text
a b c a b c b b
  ↑     ↑
  F     S
```

Duplicate `a` remove ho gaya.

Window:

```text
[b c a]
```

Length:

```text
3 - 1 + 1 = 3
```

`len = 3`

### Step 5 — `second = 4`

Character = `b`

Current window:

```text
b c a
↑   ↑
F   S(old)
```

New `b` duplicate hai.

Remove `b` from left:

```text
a b c a b c b b
  ↑       ↑
  F       S
```

After removing:

```text
[c a b]
```

`first = 2`

Length = `3`

`len = 3`


### Step 6 — `second = 5`

Character = `c`

Current window:

```text
c a b
↑   ↑
F   S
```

`c` duplicate hai.

Remove left `c`.

```text
a b c
↑   ↑
F   S
```

`first = 3`

Length = `3`

`len = 3`


### Step 7 — `second = 6`

Character = `b`

Current window:

```text
a b c
↑   ↑
F   S
```

`b` duplicate hai.

Remove from left:

```text
b c b
  ↑ ↑
  F S
```

Ab `b` duplicate nahi hai.

Window:

```text
[c b]
```

Length:

```text
6 - 4 + 1 = 2
```

`len = 3`

### Step 8 — `second = 7`

Character = `b`

Current window:

```text
c b b
↑   ↑
F   S
```

`b` duplicate hai.

Remove `c`:

```text
  b b
  ↑ ↑
  F S
```

Still duplicate `b`.

Remove `b`:

```text
    b
    ↑
    F,S
```

Now duplicate gone.

Window:

```text
[b]
```

Length = `1`

`len = 3`

### return len = 3

---

# Why Inner `while` Is Needed? ⭐

This is very important.

Suppose:

```text
s = "abba"
```

At the second `b`:

```text
a b
  ↑ duplicate b
```

We cannot simply remove one random character.

We need to move `first` until the duplicate is removed.

```text
a b b
↑   ↑
first second
```

Remove `a`:

```text
b b
↑
first
```

Still duplicate.

Remove old `b`:

```text
b
↑
```

Now duplicate is gone.

Therefore we use:

```cpp
while(count[s[second]])
```

not just `if`.

---

# Sliding Window Diagram 🪟

The window always contains **unique characters**.

```text
s = a b c a b c b b
    └─────┘
    window
```

When duplicate comes:

```text
a b c a
↑     ↑
first second
```

Shrink:

```text
  b c a
  └───┘
```

Then continue expanding.

So:

```text
Expand → Duplicate → Shrink → Expand → ...
```

This is the **Sliding Window pattern**.

---


# Complexity

**Time Complexity:** `O(n)`

Although there is a nested `while`, each character is added and removed from the window at most once.

**Space Complexity:** `O(1)`

The array has fixed size `256`.

