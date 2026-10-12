# 📝 LeetCode 438 — Find All Anagrams in a String

#### Leetcode Link
[438. Find All Anagrams in a String](https://leetcode.com/problems/find-all-anagrams-in-a-string/)

#### GFG Link
[Count Occurences of Anagrams — GFG Practice](https://www.geeksforgeeks.org/problems/count-occurences-of-anagrams5839/1?utm_source=chatgpt.com)

* Return `0` if `txt.size() < pat.size()`.
* Return the **count of anagram occurrences**, not their indices.
* Example: `txt = "forxxorfxdofr"`, `pat = "for"` → output `3`.

---

# 1. 📌 Problem Statement

Given two strings `s` and `p`, find all the starting indices of `p`'s anagrams in `s`.

An **anagram** is a word formed by rearranging the characters of another word. Both strings must contain the same characters with the same frequencies.

Return the starting indices in any order.

### Example 1

**Input:**

```text
s = "cbaebabacd"
p = "abc"
```

**Output:**

```text
[0, 6]
```

**Explanation:**

The length of `p` is `3`, so we check every window of size `3` in `s`.

```text
s = "cbaebabacd"
     └─┘
      cba  → Anagram of "abc" → Index 0
```

Another matching window:

```text
s = "cbaebabacd"
            └─┘
             bac → Anagram of "abc" → Index 6
```

Therefore, the answer is:

```text
[0, 6]
```

### Example 2

**Input:**

```text
s = "abab"
p = "ab"
```

**Output:**

```text
[0, 1, 2]
```

**Explanation:**

```text
Window    Starting Index    Anagram?
"ab"      0                 Yes
"ba"      1                 Yes
"ab"      2                 Yes
```

All three windows are anagrams of `"ab"`.

---

# Concepts

We use three important concepts.

### A. Character Hashing

Character hashing means storing the frequency of each character in an array.

Since the problem contains lowercase English letters, we need an array of size `26`.

```cpp
vector<int> phash(26, 0);
vector<int> shash(26, 0);
```

* `phash` stores the frequency of characters in `p`.
* `shash` stores the frequency of characters in the current window of `s`.

For example:

```text
p = "aab"
```

Frequency:

| Character | Frequency |
| --------- | --------: |
| a         |         2 |
| b         |         1 |
| c         |         0 |
| ...       |       ... |
| z         |         0 |

We update the frequency using:

```cpp
phash[p[i] - 'a']++;
```

**Why `p[i] - 'a'`?**

Because lowercase characters map to indices from `0` to `25`.

```text
'a' - 'a' = 0
'b' - 'a' = 1
'c' - 'a' = 2
...
'z' - 'a' = 25
```

### B. Sliding Window

A sliding window is a fixed-size section of a string that moves one character at a time.

Suppose:

```text
s = "cbaebabacd"
p = "abc"
```

The window size is:

```cpp
int window = p.size();  // 3
```

The windows are:

```text
cba
 bae
  aeb
   eba
    bab
     aba
      bac
       acd
```

Each window contains exactly `3` characters.

Instead of rebuilding the frequency array for every window, we:

1. Add the new character entering the window.
2. Remove the character leaving the window.
3. Compare the current window's frequency with `p`'s frequency.

This makes sliding window efficient.

### C. Anagram Checking

Two strings are anagrams if every character appears the same number of times in both strings.

For example:

```text
p = "abc"
window = "bca"
```

Both have the same frequencies:

```text
a → 1
b → 1
c → 1
```

Therefore, they are anagrams.

But:

```text
p = "abc"
window = "abb"
```

The frequencies differ, so they are not anagrams.

Your function `isAnagram()` compares the two frequency arrays.

---

# Approach

We will follow your code step by step.

### Step 1: Create the answer array

```cpp
vector<int> ans;
```

This stores the starting indices of all matching windows.

### Step 2: Check the string lengths

```cpp
if (s.size() < p.size())
    return ans;
```

If `s` is shorter than `p`, finding an anagram is impossible.

For example:

```text
s = "ab"
p = "abcd"
```

The answer is empty:

```text
[]
```

### Step 3: Create frequency arrays

```cpp
vector<int> phash(26, 0), shash(26, 0);
int window = p.size();
```

* `phash` stores frequencies of `p`.
* `shash` stores frequencies of the current window.
* `window` stores the required window size.

### Step 4: Count characters in `p`

```cpp
for (int i = 0; i < window; i++) {
    phash[p[i] - 'a']++;
}
```

For:

```text
p = "abc"
```

The frequencies become:

```text
a = 1
b = 1
c = 1
```

### Step 5: Traverse the string `s`

```cpp
for (int i = 0; i < s.size(); i++) {
    shash[s[i] - 'a']++;
```

Add the current character to the window.

### Step 6: Remove the character leaving the window

```cpp
if (i >= window) {
    shash[s[i - window] - 'a']--;
}
```

Once `i >= window`, the window would otherwise contain too many characters.

So we remove the character at index:

```cpp
i - window
```

For a window size of `3`, when `i = 3`, we remove the character at index `0`.

### Step 7: Compare the frequencies

```cpp
if (isAnagram(phash, shash)) {
    ans.push_back(i - window + 1);
}
```

If both frequency arrays match, we have found an anagram.

The starting index is:

```cpp
i - window + 1
```

Why?

The current character is at index `i`, and the window has `window` characters.

Therefore:

$$
\text{Starting Index} = i - \text{window} + 1
$$

---

#  C++ Code

Your approach with comments:

```cpp
class Solution {
public:

    // Check whether both frequency arrays are equal
    bool isAnagram(vector<int>& phash, vector<int>& shash) {
        for (int i = 0; i < 26; i++) {
            if (phash[i] != shash[i]) {
                return false;
            }
        }
        return true;
    }

    vector<int> findAnagrams(string s, string p) {

        vector<int> ans;

        if (s.size() < p.size())
            return ans;

        vector<int> phash(26, 0), shash(26, 0);

        int window = p.size();

        // Count characters in p
        for (int i = 0; i < window; i++) {
            phash[p[i] - 'a']++;
        }

        // Sliding window over s
        for (int i = 0; i < s.size(); i++) {

            // Add the current character
            shash[s[i] - 'a']++;

            // Remove the character outside the window
            if (i >= window) {
                shash[s[i - window] - 'a']--;
            }

            // Check whether the window is an anagram
            if (isAnagram(phash, shash)) {
                ans.push_back(i - window + 1);
            }
        }

        return ans;
    }
};
```

---

# Dry Run

Let's dry run your code using:

```text
s = "cbaebabacd"
p = "abc"
```

### Step 1: Calculate `phash`

Since:

```text
p = "abc"
```

Its frequency array contains:

```text
a = 1
b = 1
c = 1
```

All other character frequencies are `0`.

The window size is:

```text
window = 3
```

Initially:

```text
shash = [0, 0, 0, ..., 0]
ans = []
```

### Step 2: Process the sliding window

| `i` | Character added | Current window | Character removed | Anagram? | `ans`    |
| --: | --------------- | -------------- | ----------------- | -------- | -------- |
|   0 | `c`             | `c`            | None              | No       | `[]`     |
|   1 | `b`             | `cb`           | None              | No       | `[]`     |
|   2 | `a`             | `cba`          | None              | Yes      | 2-3+1 = 0 `[0]`    |
|   3 | `e`             | `bae`          | `c`               | No       | `[0]`    |
|   4 | `b`             | `aeb`          | `b`               | No       | `[0]`    |
|   5 | `a`             | `eba`          | `a`               | No       | `[0]`    |
|   6 | `b`             | `bab`          | `e`               | No       | `[0]`    |
|   7 | `a`             | `aba`          | `b`               | No       | `[0]`    |
|   8 | `c`             | `bac`          | `a`               | Yes      |8-3+1 = 6 `[0, 6]` |
|   9 | `d`             | `acd`          | `b`               | No       | `[0, 6]` |

**Final output:**

```text
[0, 6]
```

### Important clarification about the window

The table shows the window after adding the current character and removing the outgoing character.

For example, at `i = 3`:

Before processing:

```text
Previous window = "cba"
```

Add `s[3] = 'e'`:

```text
"cbae"
```

Remove `s[3 - 3] = s[0] = 'c'`:

```text
"bae"
```

Now the window again has exactly `3` characters.

---

# 🔎 Dry Run of `isAnagram()`

Consider:

```text
p = "abc"
window = "bca"
```

Frequency comparison:

| Character | `phash` | `shash` | Match? |
| --------- | ------: | ------: | ------ |
| a         |       1 |       1 | Yes    |
| b         |       1 |       1 | Yes    |
| c         |       1 |       1 | Yes    |
| d to z    |       0 |       0 | Yes    |

All 26 frequencies match.

Therefore:

```cpp
return true;
```

Now consider:

```text
p = "abc"
window = "abb"
```

| Character | `phash` | `shash` | Match? |
| --------- | ------: | ------: | ------ |
| a         |       1 |       1 | Yes    |
| b         |       1 |       2 | No     |
| c         |       1 |       0 | No     |

The function returns `false` as soon as it encounters the first mismatch.

---

# ⏱️ Time and Space Complexity

Let:

* `N` = length of string `s`
* `M` = length of string `p`

### Time Complexity: **O(N × 26 + M)** = **O(N + M)**

Why?

1. Building `phash` takes `O(M)`.
2. Traversing `s` takes `O(N)`.
3. `isAnagram()` compares 26 character frequencies for each position, taking `O(26)` per iteration.

Therefore:

$$
O(M + 26N) = O(M + N)
$$

Since the alphabet size is fixed at 26, it is treated as a constant.

### Space Complexity: **O(1)** auxiliary space

We use two arrays of size 26, independent of the input lengths.

The answer vector is excluded from auxiliary space. Including the returned indices, the total space is **O(N)** in the worst case.

