# 📝 GFG – Count Substrings with a, b and c

### GFG Link

[Count Substrings – GeeksforGeeks](https://www.geeksforgeeks.org/problems/count-substring/1)

**Difficulty:** Medium

**Pattern:** Sliding Window + Two Pointers + Frequency Array

---

# Problem Statement

You are given a string `s` consisting only of characters `a`, `b`, and `c`.

Your task is to count the number of substrings that contain **at least one occurrence of all three characters: a, b, and c**.

A substring is a contiguous part of a string.

### Example 1

```cpp
Input: s = "abcabc"

Output: 10
```

**Explanation:**

The valid substrings are:

```text
abc
abca
abcab
abcabc
bca
bcab
bcabc
cab
cabc
abc
```

Total valid substrings = 10.

### Example 2

```cpp
Input: s = "aaacb"

Output: 3
```

**Explanation:**

The valid substrings are:

```text
acb
aacb
aaacb
```

Total valid substrings = 3.

---

# Core Concepts ⭐

We use three main concepts:

1. Sliding Window
2. Two Pointers
3. Frequency Array

---

# Sliding Window

Sliding Window is a technique used to solve problems involving continuous subarrays or substrings.

We maintain a window between two pointers:

```cpp
int left = 0;
int right = 0;
```

- `left` represents the starting index of the window.
- `right` represents the ending index of the window.

We expand the window using `right` and shrink it using `left`.

### Example

```text
s = "abcabc"

        left
         ↓
         a b c
         0 1 2
             ↑
           right
```

When all three characters are present, the current window becomes valid.

---

# Frequency Array

We use a frequency array to track the occurrence of each character.

```cpp
int freq[3] = {0};
```

Character mapping:

```text
a → 0
b → 1
c → 2
```

We update the frequency using:

```cpp
freq[s[right] - 'a']++;
```

To check whether all three characters are present:

```cpp
freq[0] > 0 && freq[1] > 0 && freq[2] > 0
```

If all three conditions are true, the current window is valid.

---

# Approach – Sliding Window + Two Pointers

We solve this problem using the following steps:

### Step 1: Initialize Variables

```cpp
int n = s.size();

int freq[3] = {0};

int left = 0;
int ans = 0;
```

- `n` stores the string length.
- `freq` tracks the frequency of a, b and c.
- `left` represents the starting index.
- `ans` stores the total valid substrings.

### Step 2: Expand the Window

```cpp
for(int right = 0; right < n; right++) {
    freq[s[right] - 'a']++;
}
```

We move the `right` pointer and add the current character to the frequency array.

### Step 3: Check the Window Condition

```cpp
while(freq[0] > 0 && freq[1] > 0 && freq[2] > 0)
```

We check whether the current window contains at least one `a`, one `b`, and one `c`.

### Step 4: Count Valid Substrings

```cpp
ans += (n - right);
```

**Important Trick:**

If the current window `[left ... right]` contains all three characters, then every substring starting at `left` and ending at `right` or any position after `right` will also be valid.

Therefore, the number of valid substrings is:

```text
n - right
```

### Step 5: Shrink the Window

```cpp
freq[s[left] - 'a']--;
left++;
```

We remove the leftmost character and move `left` forward.

We continue shrinking while the window remains valid.

---

# Complete C++ Code

```cpp
class Solution {
public:
    int countSubstring(string &s) {

        int n = s.size();

        int freq[3] = {0};

        int left = 0;
        int ans = 0;

        for(int right = 0; right < n; right++) {

            // Add current character
            freq[s[right] - 'a']++;

            // Check whether all a, b, c are present
            while(freq[0] > 0 && freq[1] > 0 && freq[2] > 0) {

                // Count valid substrings
                ans += (n - right);

                // Remove left character
                freq[s[left] - 'a']--;
                left++;
            }
        }

        return ans;
    }
};
```

---

# Dry Run

**Input:**

```cpp
s = "abcabc"
```

Initially:

```cpp
n = 6;
left = 0;
ans = 0;

freq = {0, 0, 0};
```

### Iteration 1: right = 0

Current character:

```text
s[0] = 'a'
```

Update frequency:

```text
freq = {1, 0, 0}
```

Only `a` is present.

Window:

```text
a
```

Condition is false.

```text
ans = 0
```

### Iteration 2: right = 1

Current character:

```text
s[1] = 'b'
```

Update frequency:

```text
freq = {1, 1, 0}
```

Window:

```text
ab
```

`c` is missing, so condition is false.

```text
ans = 0
```

### Iteration 3: right = 2

Current character:

```text
s[2] = 'c'
```

Update frequency:

```text
freq = {1, 1, 1}
```

Window:

```text
a b c
0 1 2
```

All three characters are present.

Now:

```cpp
ans += n - right;

ans += 6 - 2;

ans += 4;
```

Valid substrings:

```text
abc
abca
abcab
abcabc
```

Now:

```text
ans = 4
```

Shrink the window:

```cpp
freq[s[left] - 'a']--;
left++;
```

Remove `a`.

```text
freq = {0, 1, 1}
left = 1
```

Now `a` is missing, so stop shrinking.

### Iteration 4: right = 3

Current character:

```text
s[3] = 'a'
```

Update frequency:

```text
freq = {1, 1, 1}
```

Window:

```text
b c a
1 2 3
```

All three characters are present.

```cpp
ans += 6 - 3;
ans += 3;
```

Valid substrings:

```text
bca
bcab
bcabc
```

Now:

```text
ans = 4 + 3 = 7
```

Shrink the window by removing `b`.

```text
freq = {1, 0, 1}
left = 2
```

Now `b` is missing.

### Iteration 5: right = 4

Current character:

```text
s[4] = 'b'
```

Update frequency:

```text
freq = {1, 1, 1}
```

Window:

```text
c a b
2 3 4
```

All three characters are present.

```cpp
ans += 6 - 4;
ans += 2;
```

Valid substrings:

```text
cab
cabc
```

Now:

```text
ans = 7 + 2 = 9
```

Remove `c` from the left.

```text
freq = {1, 1, 0}
left = 3
```

Now `c` is missing.

### Iteration 6: right = 5

Current character:

```text
s[5] = 'c'
```

Update frequency:

```text
freq = {1, 1, 1}
```

Window:

```text
a b c
3 4 5
```

All three characters are present.

```cpp
ans += 6 - 5;
ans += 1;
```

Valid substring:

```text
abc
```

Now:

```text
ans = 9 + 1 = 10
```

Remove `a`.

```text
freq = {0, 1, 1}
left = 4
```

Condition becomes false.

### Final Output

```cpp
return ans;
```

```text
Output = 10
```

---

# Dry Run Table

| right | Character | Window | Valid? | Added | ans |
|---:|---|---|---|---:|---:|
| 0 | a | a | No | 0 | 0 |
| 1 | b | ab | No | 0 | 0 |
| 2 | c | abc | Yes | 4 | 4 |
| 3 | a | bca | Yes | 3 | 7 |
| 4 | b | cab | Yes | 2 | 9 |
| 5 | c | abc | Yes | 1 | 10 |

---

# Understanding Important Code Lines

### 1. Why `freq[3] = {0}`?

```cpp
int freq[3] = {0};
```

Because the string contains only three characters: `a`, `b`, and `c`.

We need to track the frequency of all three characters.

### 2. Why `s[right] - 'a'`?

```cpp
freq[s[right] - 'a']++;
```

Characters are converted into array indexes.

```text
'a' - 'a' = 0
'b' - 'a' = 1
'c' - 'a' = 2
```

### 3. Why use `while` instead of `if`?

```cpp
while(freq[0] > 0 && freq[1] > 0 && freq[2] > 0)
```

Because after removing the leftmost character, the window may still contain all three characters.

We must continue shrinking and count all valid starting positions.

### 4. Why `ans += n - right`?

```cpp
ans += (n - right);
```

Once a window contains all three characters, extending it to the right cannot make it invalid.

Example:

```text
s = "abcabc"

Current window = "abc"
right = 2
n = 6

n - right = 6 - 2 = 4
```

Valid substrings:

```text
abc
abca
abcab
abcabc
```

Therefore, add 4.

### 5. Why move `left`?

```cpp
freq[s[left] - 'a']--;
left++;
```

We remove the leftmost character to find other valid substrings with a different starting position.

---

# Time and Space Complexity

Let `n` be the length of the string.

### Time Complexity: O(n)

- The `right` pointer traverses the string once.
- The `left` pointer also moves forward at most n times.
- Each character is added and removed at most once.

Therefore:

```text
Time Complexity = O(n)
```

### Space Complexity: O(1)

We use:

```cpp
int freq[3];
```

The frequency array has a fixed size of 3, independent of input length.

Therefore:

```text
Space Complexity = O(1)
```
