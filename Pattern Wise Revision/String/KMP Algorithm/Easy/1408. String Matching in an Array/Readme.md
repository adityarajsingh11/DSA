# 📝 LeetCode 1408 – String Matching in an Array

### 🔗 LeetCode Link

[String Matching in an Array](https://leetcode.com/problems/string-matching-in-an-array/)

### 🔗 GFG Link

No exact GFG coding-practice equivalent verified.

---

# Problem Statement

You are given an array of strings `words`.

Return all strings that are a **substring of another word** in the same array.

A word should not be compared with itself. Each qualifying word should appear only once in the answer.

### Example 1

```cpp
words = {"mass", "as", "hero", "superhero"};
```

**Output:**

```cpp
{"as", "hero"};
```

**Explanation:**

* `"as"` is a substring of `"mass"`.
* `"hero"` is a substring of `"superhero"`.
* `"mass"` and `"superhero"` are not substrings of any other word.

### Example 2

```cpp
words = {"leetcode", "et", "code"};
```

**Output:**

```cpp
{"et", "code"};
```

**Explanation:**

* `"et"` is a substring of `"leetcode"`.
* `"code"` is a substring of `"leetcode"`.

---

# Core Concept ⭐

**String Matching + Substring Search**

We have two approaches:

1. **Brute Force:** Use C++ `find()` to check whether a word occurs inside another word.
2. **KMP Algorithm:** Build an LPS array and use KMP to search for a word efficiently.

Let:

* `n` = number of words.
* `m` = maximum length of any word.

---

# Method 1 – Brute Force

## Approach

For every word `words[i]`:

1. Compare it with every other word `words[j]`.
2. Skip it when `i == j`.
3. Use `find()` to check whether `words[i]` exists inside `words[j]`.
4. If found, add `words[i]` to the answer and stop checking that word.

### Complete Code 💻

```cpp
class Solution {
public:
    vector<string> stringMatching(vector<string>& words) {
        int n = words.size();
        vector<string> ans;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (i != j &&
                    words[j].find(words[i]) < words[j].size()) {

                    ans.push_back(words[i]);
                    break;
                }
            }
        }

        return ans;
    }
};
```

##  Dry Run

Input:

```text
words = ["mass", "as", "hero", "superhero"]
```

| `i` | Current word  | `j` | Word being searched inside | Result                  |
| --: | ------------- | --: | -------------------------- | ----------------------- |
|   0 | `"mass"`      |   1 | `"as"`                     | `"mass"` not found      |
|   0 | `"mass"`      |   2 | `"hero"`                   | Not found               |
|   0 | `"mass"`      |   3 | `"superhero"`              | Not found               |
|   1 | `"as"`        |   0 | `"mass"`                   | Found at index 2        |
|   2 | `"hero"`      |   0 | `"mass"`                   | Not found               |
|   2 | `"hero"`      |   1 | `"as"`                     | Not found               |
|   2 | `"hero"`      |   3 | `"superhero"`              | Found                   |
|   3 | `"superhero"` |   0 | `"mass"`                   | Not found               |
|   3 | `"superhero"` |   1 | `"as"`                     | Not found               |
|   3 | `"superhero"` |   2 | `"hero"`                   | `"superhero"` not found |

Final answer:

```text
["as", "hero"]
```

**Why is `break` necessary?**

Once a word is found inside another word, we add it to the answer and stop checking it. Otherwise, the same word might be added multiple times.

## Complexity

* **Time:** `O(n² × m²)` worst case.
* **Auxiliary space:** `O(1)`, excluding the output vector.

The substring search can take `O(m²)` in the worst case for a word of length at most `m`.

---

# Method 2 – KMP + LPS Array 🚀

This method uses the KMP algorithm you learned in LeetCode 28.

## Core Concept

**KMP = LPS Construction + Pattern Matching**

Instead of repeatedly comparing characters from the beginning, KMP uses the LPS array to skip unnecessary comparisons.

Suppose:

```text
Pattern = "ABAB"
```

Its LPS array is:

```text
Pattern: A  B  A  B
Index:   0  1  2  3
LPS:     0  0  1  2
```

The LPS array helps us decide where to continue matching after a mismatch.

### What are we doing in this problem?

For every word:

1. Build its LPS array once.
2. Search for it inside every other word using KMP.
3. If a match is found, add the word to the answer and break.

---

# KMP Code 💻

```cpp
class Solution {
public:

    // Build the LPS array
    vector<int> getLPS(string &s) {
        int n = s.size();
        vector<int> lps(n, 0);

        int prefix = 0;
        int suffix = 1;

        while (suffix < n) {

            if (s[prefix] == s[suffix]) {
                lps[suffix] = prefix + 1;
                prefix++;
                suffix++;
            }
            else {
                if (prefix == 0) {
                    lps[suffix] = 0;
                    suffix++;
                }
                else {
                    prefix = lps[prefix - 1];
                }
            }
        }

        return lps;
    }

    // Search pattern using KMP
    bool isSubstring(string &pat, string &txt, vector<int> &lps) {
        
        int i = 0;  // iterating txt
        int j = 0;  // iterating pat

        while (i < txt.size()) {

            if (txt[i] == pat[j]) {
                i++;
                j++;

                if (j == pat.size())
                    return true;
            }
            else {
                if (j > 0)
                    j = lps[j - 1];
                else
                    i++;
            }
        }

        return false;
    }

    vector<string> stringMatching(vector<string>& words) {

        vector<string> ans;
        int n = words.size();

        for (int i = 0; i < n; i++) {

            vector<int> lps = getLPS(words[i]);  // isko match krna h

            for (int j = 0; j < n; j++) {

                if(i == j)
                continue;

                if(words[i].size() <= words[j].size() &&
                    isSubstring(words[i], words[j], lps)) {

                    ans.push_back(words[i]);
                    break;
                }
            }
        }

        return ans;
    }
};
```

---

# KMP Dry Run – Step by Step 🔍

Let's use the same example:

```text
words = ["mass", "as", "hero", "superhero"]
```

Expected output:

```text
["as", "hero"]
```

We'll trace the most important matches and mismatches.

## Step 1: Current word = `"mass"`

We build its LPS array.

```text
Pattern = m a s s
Index   = 0 1 2 3
LPS     = 0 0 0 0
```

Now we search `"mass"` inside the other words.

### Search inside `"as"`

```text
Pattern = m a s s
Text    = a s
```

The first characters do not match:

```text
Text[0]    = 'a'
Pattern[0] = 'm'
```

Since `j == 0`, KMP increments `i` and tries the next text character.

```text
Text[1]    = 's'
Pattern[0] = 'm'
```

Mismatch again. The text ends, so `"mass"` is not found inside `"as"`.

The same pattern is not found inside `"hero"` or `"superhero"`.

Therefore, `"mass"` is not added to the answer.


## Step 2: Current word = `"as"`

Build its LPS array:

```text
Pattern = a s
Index   = 0 1
LPS     = 0 0
```

Now search `"as"` inside `"mass"`.

```text
Text    = m a s s
Pattern = a s
```

Initially:

```text
i = 0
j = 0
```

### Detailed Dry Run

| Step | `i` | `j` | `txt[i]` | `pat[j]` | Action                       |
| ---: | --: | --: | -------- | -------- | ---------------------------- |
|    1 |   0 |   0 | `m`      | `a`      | Mismatch; `j == 0`, so `i++` |
|    2 |   1 |   0 | `a`      | `a`      | Match; `i++`, `j++`          |
|    3 |   2 |   1 | `s`      | `s`      | Match; `i++`, `j++`          |

Now:

```text
i = 3
j = 2
```

Since:

```cpp
j == pat.size()
```

the complete pattern has been found.

**Therefore, `isSubstring()` returns `true`.**

The outer function executes:

```cpp
ans.push_back(words[i]);
break;
```

Here, the outer-loop `i` is the index of `"as"` in `words`, so `"as"` is added to the answer.

```text
ans = ["as"]
```

**Important:** The `i` inside `isSubstring()` is a different local variable from the outer-loop `i`.


## Step 3: Current word = `"hero"`

Build its LPS array:

```text
Pattern = h e r o
Index   = 0 1 2 3
LPS     = 0 0 0 0
```

Search `"hero"` inside `"mass"` and `"as"`.

No complete match is found.

Now search `"hero"` inside `"superhero"`.

```text
Text    = s u p e r h e r o
Pattern = h e r o
```

### Detailed Dry Run

Initially:

```text
i = 0
j = 0
```

| Step | `i` | `j` | `txt[i]` | `pat[j]` | Action                  |
| ---: | --: | --: | -------- | -------- | ----------------------- |
|    1 |   0 |   0 | `s`      | `h`      | Mismatch; increment `i` |
|    2 |   1 |   0 | `u`      | `h`      | Mismatch; increment `i` |
|    3 |   2 |   0 | `p`      | `h`      | Mismatch; increment `i` |
|    4 |   3 |   0 | `e`      | `h`      | Mismatch; increment `i` |
|    5 |   4 |   0 | `r`      | `h`      | Mismatch; increment `i` |
|    6 |   5 |   0 | `h`      | `h`      | Match; `i++`, `j++`     |
|    7 |   6 |   1 | `e`      | `e`      | Match; `i++`, `j++`     |
|    8 |   7 |   2 | `r`      | `r`      | Match; `i++`, `j++`     |
|    9 |   8 |   3 | `o`      | `o`      | Match; `i++`, `j++`     |

Now:

```text
j = 4
pat.size() = 4
```

The complete pattern has been found.

```text
ans = ["as", "hero"]
```

The outer loop executes `break` because `"hero"` has already been confirmed as a substring of another word.


## Step 4: Current word = `"superhero"`

We check whether `"superhero"` is a substring of `"mass"`, `"as"`, or `"hero"`.

It cannot fit inside these shorter strings.

The size check:

```cpp
words[i].size() <= words[j].size()
```

prevents us from running KMP when the candidate pattern is longer than the text.

Therefore, `"superhero"` is not added.

### Final Output

```text
["as", "hero"]
```

---

# Understanding the Most Important KMP Lines

### A. Building the LPS array

```cpp
vector<int> lps = getLPS(words[i]);
```

We build the LPS array for the current pattern only once, before searching it inside other words.

### B. Matching characters

```cpp
if (txt[i] == pat[j]) {
    i++;
    j++;
}
```

Both pointers move forward when the characters match.

### C. Mismatch after some matches

```cpp
j = lps[j - 1];
```

KMP uses the LPS array to reuse the previously matched prefix. The text pointer `i` does not move backward.

### D. Complete match found

```cpp
if (j == pat.size())
    return true;
```

When `j` reaches the pattern length, the complete pattern has been found.

### E. Avoiding duplicate results

```cpp
ans.push_back(words[i]);
break;
```

We add the word only once, even if it appears inside multiple other words.

---

# Time and Space Complexity 📈

Let:

* `n` = number of words.
* `m` = maximum length of any word.

### Brute Force

* **Time:** `O(n² × m²)` worst case.
* **Auxiliary space:** `O(1)`, excluding the answer.

### KMP + LPS

**1. LPS construction**

Each word's LPS array takes `O(m)` time. Across all words, the total is at most `O(n × m)`.

**2. KMP searching**

There are at most `O(n²)` word pairs to consider. Each KMP search takes `O(m)` time in the worst case.

Therefore:

* **Time:** `O(n² × m)`.
* **Auxiliary space:** `O(m)` for the LPS array.

The answer vector is excluded from auxiliary space.

| Approach               | Time Complexity         | Auxiliary Space |
| ---------------------- | ----------------------- | --------------- |
| Brute Force + `find()` | `O(n² × m²)` worst case | `O(1)`          |
| KMP + LPS              | **`O(n² × m)`**         | `O(m)`          |
