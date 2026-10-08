# 📝 LeetCode 424 - Longest Repeating Character Replacement

### LeetCode Link

[424. Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/)

### GFG Link

[Longest Repeating Character Replacement](https://www.geeksforgeeks.org/problems/longest-repeating-character-replacement/1)

---

# Problem Statement

You are given a string `s` containing uppercase English letters and an integer `k`.

You can replace **at most `k` characters** in the string.

Find the length of the **longest substring** that can be converted into a string containing only **one same character**.

### Example

```text
s = "AABABBA"
k = 1
```

We can take:

```text
"ABAB"
```

There are:

```text
A B A B
```

Most frequent character = `A` → 2 times.

We need to change the other `B`s:

```text
A B A B
↑   ↑
A   A
```

Only `1` replacement is required for `"AABA"` or `"ABAB"` depending on window.

Maximum valid length = **4**

```text
Output = 4
```

---

# Core Concept ⭐

This problem has **two approaches**:

### Brute Force

```text
Generate every substring
        ↓
Count frequency
        ↓
Find maximum frequency
        ↓
changes = windowSize - maxFreq
        ↓
if changes <= k → valid
```

### Optimized

```text
Sliding Window
      +
Frequency Array
      +
Maximum Frequency
```

The important formula is:

```text
changes required
        =
window size - maximum frequency
```

---

# ⭐ Why `windowSize - maxFreq`?

Suppose:

```text
window = "AABAB"
```

Frequency:

```text
A → 3
B → 2
```

Maximum frequency:

```text
maxFreq = 3
```

If we want the entire window to become:

```text
AAAAA
```

we already have 3 `A`s.

So we need to replace:

```text
5 - 3 = 2
```

characters.

Therefore:

```text
changes = windowSize - maxFreq
```

If:

```text
changes <= k
```

➡️ Window is valid.

If:

```text
changes > k
```

➡️ Window is invalid and we shrink it.

---

# Approach 1 — Brute Force

Your code:

```cpp
class Solution {
public:
    int characterReplacement(string s, int k) {

        int n = s.size();
        int maxlen = 0;

        for (int i = 0; i < n; i++) {

            vector<int> hash(26, 0);
            int maxfreq = 0;

            for (int j = i; j < n; j++) {

                hash[s[j] - 'A']++;

                maxfreq = max(maxfreq,
                              hash[s[j] - 'A']);

                int windowSize = j - i + 1;

                int changes = windowSize - maxfreq;

                if (changes <= k) {
                    maxlen = max(maxlen, windowSize);
                }
                else {
                    break;
                }
            }
        }

        return maxlen;
    }
};
```

### Brute Force Logic

For every possible starting position:

```text
i
↓
Generate substring using j
```

For example:

```text
s = "AABABBA"
```

For `i = 0`:

```text
A
AA
AAB
AABA
AABAB
...
```

For every window:

1. Count characters.
2. Find `maxfreq`.
3. Calculate:

```text
changes = windowSize - maxfreq
```

4. If `changes <= k`, update answer.
5. Otherwise break.

### Complexity

**Time:** `O(n²)`

**Space:** `O(26)` → `O(1)`

---

# 🚀 Approach 2 — Optimized Sliding Window

Your optimized code:

```cpp
class Solution {
public:
    int characterReplacement(string s, int k) {

        vector<int> freq(26, 0);

        int left = 0;
        int maxFreq = 0;
        int maxLen = 0;

        for (int right = 0; right < s.size(); right++) {

            freq[s[right] - 'A']++;

            // Maximum frequency inside current window
            maxFreq = max(maxFreq,
                          freq[s[right] - 'A']);

            // Required replacements > k
            // => shrink window
            while ((right - left + 1) - maxFreq > k) {

                freq[s[left] - 'A']--;

                left++;
            }

            // Current window is valid
            maxLen = max(maxLen,
                         right - left + 1);
        }

        return maxLen;
    }
};
```

---

# 🔥 Optimized Approach Deep Understanding

This is the most important part.

We maintain a window:

```text
[left ........ right]
```

### `right`

`right` window ko **expand** karta hai.

```cpp
right++
```

### `left`

Agar window invalid ho jaye, `left` window ko **shrink** karta hai.

```cpp
left++
```

So:

```text
          Sliding Window
                ↓
       ┌────────┴────────┐
       ↓                 ↓
    Expand             Shrink
    right++            left++
```

---

## Step 1 — Frequency Array

```cpp
vector<int> freq(26, 0);
```

Because string contains uppercase letters:

```text
A B C D ... Z
```

So only 26 positions are required.

For example:

```text
freq[0] → A
freq[1] → B
freq[2] → C
...
```

If:

```text
freq['A' - 'A']++;
```

then:

```text
freq[0]++;
```



## Step 2 — Expand Window

```cpp
for(int right = 0; right < s.size(); right++)
```

Every time `right` moves, we add:

```cpp
freq[s[right] - 'A']++;
```

Example:

```text
s = "AABABBA"

right = 0

A
↑
right
```

Frequency:

```text
A = 1
```



## Step 3 — Maintain `maxFreq`

```cpp
maxFreq = max(maxFreq, freq[s[right] - 'A']);
```

`maxFreq` means:

> Current window mein kisi bhi character ki maximum frequency.

Example:

```text
Window = "AABA"
```

Frequency:

```text
A = 3
B = 1
```

Therefore:

```text
maxFreq = 3
```


## Step 4 — Check Required Replacements

Formula:

```text
windowSize = right - left + 1
```

and:

```text
changes = windowSize - maxFreq
```

So condition:

```cpp
while((right-left+1) - maxFreq > k)
```

means:

```text
required changes > allowed changes
```

Therefore:

```text
Window invalid ❌
```

and we shrink it.


## Step 5 — Shrink Window

```cpp
freq[s[left] - 'A']--;
left++;
```

We remove the leftmost character.

Example:

```text
A A B A B
↑       ↑
L       R
```

If window is invalid:

```text
remove A
```

Then:

```text
  A B A B
  ↑     ↑
  L     R
```

---

# 🚨 Important Point About `maxFreq`

A very important thing in this optimized solution:

When we remove a character from the left, we **do not decrease `maxFreq`**.

You may wonder:

> "Agar maximum frequency wala character window se remove hua, toh `maxFreq` decrease kyun nahi kar rahe?"

Because we only need `maxFreq` as a **historical maximum** to make the sliding window efficient.

The algorithm still gives the correct maximum length.

For example, suppose:

```text
maxFreq = 4
```

and after shrinking actual frequency becomes:

```text
A = 3
```

We may temporarily have:

```text
windowSize - maxFreq <= k
```

even if the actual current maximum is slightly smaller.

This does **not cause us to miss a better answer**, and the standard optimized solution works in `O(n)`.

For interview purposes, remember:

> `maxFreq` is only increased while expanding; it is not recalculated/decreased while shrinking.

---

# 🔥 Proper Dry Run

Take the standard example:

```text
s = "AABABBA"
k = 1
```

We want:

```text
Longest valid window
```


## Initial

```text
left = 0
maxFreq = 0
maxLen = 0
```


## Step 1 — `right = 0`

Character:

```text
A
```

Window:

```text
[A]
 ↑
 L,R
```

Frequency:

```text
A = 1
```

```text
maxFreq = 1
windowSize = 1
changes = 1 - 1 = 0
```

`0 <= 1` ✅

```text
maxLen = 1
```

## Step 2 — `right = 1`

Add `A`.

```text
[A A]
 ↑ ↑
 L R
```

Frequency:

```text
A = 2
```

```text
maxFreq = 2
windowSize = 2

changes = 2 - 2
        = 0
```

Valid ✅

```text
maxLen = 2
```

## Step 3 — `right = 2`

Add `B`.

```text
[A A B]
 ↑    ↑
 L    R
```

Frequency:

```text
A = 2
B = 1
```

```text
maxFreq = 2
windowSize = 3

changes = 3 - 2
        = 1
```

`1 <= k` ✅

Valid.

```text
maxLen = 3
```

We can make:

```text
A A B
↓ ↓ ↓
A A A
```

Only 1 replacement.


## Step 4 — `right = 3`

Add `A`.

```text
[A A B A]
 ↑      ↑
 L      R
```

Frequency:

```text
A = 3
B = 1
```

```text
maxFreq = 3
windowSize = 4

changes = 4 - 3
        = 1
```

`1 <= k` ✅

```text
maxLen = 4
```

This window can become:

```text
A A B A
↓ ↓ ↓ ↓
A A A A
```

Only `B` needs replacement.



## Step 5 — `right = 4`

Add `B`.

```text
[A A B A B]
 ↑        ↑
 L        R
```

Frequency:

```text
A = 3
B = 2
```

```text
maxFreq = 3
windowSize = 5

changes = 5 - 3
        = 2
```

But:

```text
k = 1
```

So:

```text
2 > 1
```

❌ Invalid window.

## Shrink

Remove `s[left] = A`.

```text
A [A B A B]
   ↑     ↑
   L     R
```

Frequency becomes:

```text
A = 2
B = 2
```

`left = 1`

Check again:

```text
windowSize = 4
maxFreq = 3
```

Remember, `maxFreq` remains `3`.

```text
changes = 4 - 3
        = 1
```

Valid ✅

So:

```text
window = "ABAB"
length = 4
```

```text
maxLen = 4
```



## Step 6 — `right = 5`

Add `B`.

Current:

```text
[A B A B]
```

Add B:

```text
[A B A B B]
 ↑        ↑
 L        R
```

Actual frequencies:

```text
A = 2
B = 3
```

`maxFreq` becomes:

```text
3
```

Window size:

```text
5
```

Changes:

```text
5 - 3 = 2
```

`2 > 1` ❌

Shrink.

Remove left `A`:

```text
[B A B B]
 ↑     ↑
 L     R
```

Now:

```text
A = 1
B = 3
```

Window size:

```text
4
```

```text
changes = 4 - 3
        = 1
```

Valid ✅

```text
maxLen = 4
```


## Step 7 — `right = 6`

Add final `A`.

```text
[B A B B A]
 ↑        ↑
 L        R
```

Frequency:

```text
A = 2
B = 3
```

```text
maxFreq = 3
windowSize = 5

changes = 5 - 3
        = 2
```

Invalid ❌

Shrink:

Remove left `B`.

```text
[A B B A]
 ↑     ↑
 L     R
```

Frequency:

```text
A = 2
B = 2
```

But `maxFreq` remains `3`.

```text
windowSize = 4
changes = 4 - 3
        = 1
```

Valid ✅

```text
maxLen = 4
```

MaxLen maintain krna h har step m kyuke last m wahi ans hoga 

---

# 📊 Complete Dry Run

| right | Added | Window after shrinking | maxFreq | Window Size | Changes | Valid? | maxLen |
| ----: | :---: | :--------------------- | ------: | ----------: | ------: | :----: | -----: |
|     0 |   A   | `A`                    |       1 |           1 |       0 |    ✅   |      1 |
|     1 |   A   | `AA`                   |       2 |           2 |       0 |    ✅   |      2 |
|     2 |   B   | `AAB`                  |       2 |           3 |       1 |    ✅   |      3 |
|     3 |   A   | `AABA`                 |       3 |           4 |       1 |    ✅   |      4 |
|     4 |   B   | `ABAB`                 |       3 |           4 |       1 |    ✅   |      4 |
|     5 |   B   | `ABBB`                 |       3 |           4 |       1 |    ✅   |      4 |
|     6 |   A   | `BBAA`                 |       3 |           4 |       1 |    ✅   |      4 |

Final:

```text
Answer = 4
```

---

# 🧠 Why Optimized is `O(n)`?

Brute force:

```text
i → j
```

tries many substrings:

```text
O(n²)
```

Optimized:

```text
left  → only moves forward
right → only moves forward
```

Each character enters the window once and leaves the window at most once.

Therefore:

```text
O(n)
```

---

# 🔥 Brute Force vs Optimized

|              | Brute Force             | Optimized                |
| ------------ | ----------------------- | ------------------------ |
| Technique    | Generate substrings     | Sliding Window           |
| Pointers     | `i`, `j`                | `left`, `right`          |
| Frequency    | New array for every `i` | One frequency array      |
| Time         | `O(n²)`                 | **O(n)**                 |
| Space        | O(26)                   | O(26)                    |
| Main Formula | `windowSize - maxfreq`  | Same                     |
| Best for     | Understanding           | Interview/Final solution |

---

# ⭐ Pattern Recognition

Whenever you see:

> **Longest substring + at most K replacements/changes**

Think:

```text
Sliding Window
        +
Frequency
        +
Condition
```

Here the condition is:

```text
windowSize - maxFreq <= k
```
