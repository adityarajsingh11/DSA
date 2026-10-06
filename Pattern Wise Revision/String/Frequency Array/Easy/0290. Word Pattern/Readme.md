# 📝 LeetCode 290 - Word Pattern

### LeetCode Link

#### [290. Word Pattern](https://leetcode.com/problems/word-pattern/)

### GFG Link

No exact GFG equivalent needed for this solution.

---

# Problem Statement

Given a `pattern` and a string `s`, determine whether `s` follows the same pattern.

Each character in `pattern` must map to **exactly one word**, and each word must map to **exactly one character**.

### Example 1

```text
pattern = "abba"
s = "dog cat cat dog"

a → dog
b → cat

a → dog
b → cat

✅ true
```

### Example 2

```text
pattern = "abba"
s = "dog cat cat fish"

a → dog
b → cat
b → cat
a → fish ❌

a was already mapped to dog.
```

---

# Core Concept ⭐

## Two-Way Mapping + String Splitting

This problem has **2 main parts**:

```text
String s
   ↓
Split into words
   ↓
vector<string> words
   ↓
Two-way mapping
   ↓
pattern character ↔ word
```

We use:

```cpp
unordered_map<char, string> mapP;
unordered_map<string, char> mapW;
```

### `mapP`

```text
pattern character → word
```

Example:

```text
a → dog
b → cat
```

### `mapW`

```text
word → pattern character
```

Example:

```text
dog → a
cat → b
```

This is exactly the same **two-way / bijective mapping concept** we used in **LC 205 - Isomorphic Strings**, but here one side is a **character** and the other side is a **word**.

---

# 1. Split String into Words

The input:

```text
"dog cat cat dog"
```

needs to become:

```cpp
["dog", "cat", "cat", "dog"]
```

Your helper function does this:

```cpp
vector<string> splitWords(const string &s) {

    vector<string> words;
    string word = "";

    for (int i = 0; i < s.size(); i++) {

        if (s[i] != ' ') {
            word += s[i];
        }

        else {
            if (!word.empty()) {
                words.push_back(word);
                word = "";
            }
        }
    }

    if(!word.empty()) {
        words.push_back(word);
    }

    return words;
}
```

### Example

```text
s = "dog cat cat dog"

        Split
          ↓

┌─────┬─────┬─────┬─────┐
│ dog │ cat │ cat │ dog │
└─────┴─────┴─────┴─────┘
   0     1     2     3
```

---

# Why `word.empty()`?

```cpp
if (!word.empty())
```

We only add a word when it actually contains characters.

For example:

```text
"dog  cat"
     ↑
  extra space
```

We don't want to add an empty string.

---

# Why Add the Last Word Separately?

Suppose:

```text
s = "dog cat dog"
```

The last word `dog` is not followed by a space.

Therefore, the `else` block won't execute for it.

So after the loop:

```cpp
if(!word.empty())
    words.push_back(word);
```

adds the last word.

---

# 2. Check Length ⭐

```cpp
if (pattern.size() != words.size())
    return false;
```

Example:

```text
pattern = "abba"
          ↓↓↓↓
          4 characters

words = ["dog","cat","cat","dog"]
         ↓   ↓   ↓   ↓
         4 words
```

So continue.

But:

```text
pattern = "abb"
words = ["dog","cat","cat","dog"]

3 != 4

❌ false
```

---

# 3. Create Two Maps

```cpp
unordered_map<char, string> mapP;
unordered_map<string, char> mapW;
```

Visual:

```text
             mapP
       pattern → word

          a ─────→ dog
          b ─────→ cat


             mapW
       word → pattern

         dog ─────→ a
         cat ─────→ b
```

---

# 4. First-Time Mapping

```cpp
if (mapP.find(c) == mapP.end() &&
    mapW.find(w) == mapW.end())
```

This means:

```text
c is not mapped yet
AND
w is not mapped yet
```

Then:

```cpp
mapP[c] = w;
mapW[w] = c;
```

For:

```text
c = 'a'
w = "dog"
```

we store:

```text
mapP:

'a' → "dog"


mapW:

"dog" → 'a'
```

---

# 5. Consistency Check ⭐

If mapping already exists:

```cpp
else {
    if (mapP[c] != w || mapW[w] != c)
        return false;
}
```

Suppose:

```text
pattern = "abba"
s       = "dog cat cat dog"
```

### i = 0

```text
a → dog
```

Store:

```text
a → dog
dog → a
```

### i = 1

```text
b → cat
```

Store:

```text
b → cat
cat → b
```

### i = 2

```text
b → cat
```

Already exists:

```text
b → cat ✅
cat → b ✅
```

### i = 3

```text
a → dog
```

Already exists:

```text
a → dog ✅
dog → a ✅
```

Therefore:

```text
✅ true
```

---

# Why Two Maps? ⭐

Consider:

```text
pattern = "ab"
s = "dog dog"
```

First:

```text
a → dog
```

Then:

```text
b → dog
```

If we only check:

```text
pattern → word
```

we might allow:

```text
a → dog
b → dog ❌
```

But this violates one-to-one mapping.

`mapW` catches it:

```text
dog → a
```

Now `b → dog` tries:

```text
mapW["dog"] == 'a'
```

but current character is:

```text
'b'
```

So:

```text
'a' != 'b'

❌ false
```

---

# Code

```cpp
class Solution {
public:

    // Split string into words
    vector<string> splitWords(const string &s) {

        vector<string> words;
        string word = "";

        for (int i = 0; i < s.size(); i++) {

            if (s[i] != ' ') {
                word += s[i];
            }
            else {
                if (!word.empty()) {
                    words.push_back(word);
                    word = "";
                }
            }
        }

        // Add last word
        if (!word.empty()) {
            words.push_back(word);
        }

        return words;
    }

    bool wordPattern(string pattern, string s) {

        // Step 1: Split s into words
        vector<string> words = splitWords(s);

        // Step 2: Length check
        if (pattern.size() != words.size())
            return false;

        // Step 3: Two-way mapping
        unordered_map<char, string> mapP;
        unordered_map<string, char> mapW;

        for (int i = 0; i < pattern.size(); i++) {

            char c = pattern[i];
            string w = words[i];

            // First-time mapping
            if (mapP.find(c) == mapP.end() &&
                mapW.find(w) == mapW.end()) {

                mapP[c] = w;
                mapW[w] = c;
            }

            // Check existing mapping
            else {

                if (mapP[c] != w || mapW[w] != c)
                    return false;
            }
        }

        return true;
    }
};
```

---

# Dry Run

### Input

```text
pattern = "abba"
s = "dog cat cat dog"
```

After splitting:

```text
words = ["dog", "cat", "cat", "dog"]
```

### Mapping Table

| i | Pattern | Word | `mapP`  | `mapW`  | Result       |
| - | ------- | ---- | ------- | ------- | ------------ |
| 0 | a       | dog  | a → dog | dog → a | Add          |
| 1 | b       | cat  | b → cat | cat → b | Add          |
| 2 | b       | cat  | b → cat | cat → b | ✅ Consistent |
| 3 | a       | dog  | a → dog | dog → a | ✅ Consistent |

Final:

```text
a ↔ dog
b ↔ cat

✅ true
```

---

# Pattern Recognition 🧠

When you see:

```text
pattern
+
string of words
+
one-to-one mapping
```

Think:

> **Two-Way HashMap / Bijection**

```text
Character ↔ Word
```

Same concept as:

```text
LC 205:
Character ↔ Character

LC 290:
Character ↔ Word
```


---

# 🔗 Previous Question Connection

### [LC 205 - Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/)

```text
LC 205
Character ↔ Character
      ↓
Two-way mapping
```

```text
LC 290
Character ↔ Word
      ↓
Two-way mapping
```

### Same Core Pattern ⭐

```text
        BIJECTION
           ↓
    ┌──────┴──────┐
    ↓             ↓
  map 1         map 2
    ↓             ↓
 A → B          B → A
```

**Remember:**
**LC 205 → Character ↔ Character**
**LC 290 → Character ↔ Word**
**Both use the same Two-Way Mapping / Bijection concept.**

---

# Complexity

Let `n` = length of `s` and `m` = number of characters in `pattern`.

**Time:** `O(n + m)` average

**Space:** `O(n + m)` for words + hash maps.
