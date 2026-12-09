# 📝 LeetCode 4131 – Decrypt the Message

### LeetCode Link
[4131. Decrypt the Message](https://leetcode.com/problems/decrypt-the-message/)

### GFG Link
There is no exact GFG equivalent of this problem.

---

# Problem Statement

You are given a string `s` representing an encrypted message containing one or more tokens (words).

Each token follows this format:

```text
word#key
```

For example:

```text
abc#1
```

Here:
- `abc` is the encrypted word.
- `1` is the encryption key.

To decrypt the message, we need to:

1. Shift every character **backward** by the given key.
2. If we move backward from `'a'`, we wrap around to `'z'`.
3. Remove `#` and the key from the final message.
4. Keep all decrypted words in their original order.
5. Separate words using a single space.

**Important:** The key can contain multiple digits, such as `27`, `35`, etc.

---

# Understanding the Question with Examples

### Example 1

**Input:**
```cpp
s = "abc#1";
```

Here, the key is `1`.

We need to shift every character backward by one position.

```text
a → z
b → a
c → b
```

Therefore:

```text
abc → zab
```

**Output:**
```cpp
"zab"
```

### Example 2

**Input:**
```cpp
s = "az#2 bcd#27";
```

There are two encrypted words.

**First word: `az#2`**

Key = 2

```text
a → y
z → x
```

Result:

```text
yx
```

**Second word: `bcd#27`**

Key = 27.

Since the alphabet contains 26 letters:

```text
27 % 26 = 1
```

Therefore, shifting backward by 27 is equivalent to shifting backward by 1.

```text
b → a
c → b
d → c
```

Result:

```text
abc
```

**Final Output:**
```cpp
"yx abc"
```

---

# Core Concept ⭐

**String Manipulation + Character Manipulation + Modulo**

We need to perform three main tasks:

1. Extract each encrypted word.
2. Extract its key.
3. Decrypt every character using the key.

### How will we extract words without `stringstream`?

We will use a normal `while` loop and an index `i`.

For example:

```text
s = "az#2 bcd#27"
```

Our index will traverse the string and extract:

```text
First token  = az#2
Second token = bcd#27
```

We will use:
- `while` loop to extract the word.
- `while` loop to extract the key.
- Normal `for` loop to decrypt each character.

### Important Formula

```cpp
word[j] = 'a' + (word[j] - 'a' - key + 26) % 26;
```

Let's understand this formula.

Suppose:

```text
ch = 'a'
key = 1
```

We want:

```text
a → z
```

Calculation:

```text
('a' - 'a' - 1 + 26) % 26

= (0 - 1 + 26) % 26

= 25
```

Now:

```text
'a' + 25 = 'z'
```

Therefore, we get the correct character.

### Why do we use `% 26`?

Because the English alphabet contains 26 letters.

For example:

```cpp
key = 27 % 26;
key = 1;
```

Shifting backward by 27 is the same as shifting backward by 1.

---

# C++ Solution

Your approach (without `stringstream`, `stoi()`, or range-based loops):

```cpp
class Solution {
public:
    string decryptMessage(string s) {
        string ans = "";
        int i = 0;

        while (i < s.size()) {
            string word = "";

            // Extract word until '#'
            while (i < s.size() && s[i] != '#') {
                word += s[i];
                i++;
            }

            i++; // Skip '#'

            // Extract key
            int key = 0;

            while (i < s.size() && s[i] != ' ') {
                key = key * 10 + (s[i] - '0');
                i++;
            }

            key = key % 26;

            // Decrypt the word
            for (int j = 0; j < word.size(); j++) {
                word[j] = 'a' + (word[j] - 'a' - key + 26) % 26;
            }

            // Add space between words
            if (!ans.empty()) {
                ans += " ";
            }

            ans += word;

            i++; // Skip space
        }

        return ans;
    }
};
```

---

# Code Explanation

### 1. Initialize Variables

```cpp
string ans = "";
int i = 0;
```

- `ans` stores the final decrypted message.
- `i` traverses the input string.

### 2. Extract the Encrypted Word

```cpp
string word = "";

while (i < s.size() && s[i] != '#') {
    word += s[i];
    i++;
}
```

We keep adding characters to `word` until we encounter `#`.

Example:

```text
s = "abc#1"

word = "abc"
```

When `#` is found, the loop stops.

### 3. Skip `#`

```cpp
i++;
```

We move to the next character because we don't need `#`.

### 4. Extract the Key

```cpp
int key = 0;

while (i < s.size() && s[i] != ' ') {
    key = key * 10 + (s[i] - '0');
    i++;
}
```

This loop extracts the complete integer key.

**Why do we use `key * 10`?**

Suppose the key is `27`.

First digit:

```text
key = 0 * 10 + 2
key = 2
```

Second digit:

```text
key = 2 * 10 + 7
key = 27
```

This way, we can handle multiple-digit keys without using `stoi()`.

### 5. Reduce the Key

```cpp
key = key % 26;
```

Since there are only 26 letters, we don't need to shift more than 25 positions.

Example:

```text
27 % 26 = 1
52 % 26 = 0
```

### 6. Decrypt the Word

```cpp
for (int j = 0; j < word.size(); j++) {
    word[j] = 'a' + (word[j] - 'a' - key + 26) % 26;
}
```

This is a normal `for` loop.

- `j` traverses every character.
- `word[j]` accesses the current character.
- The formula shifts it backward by `key` positions.

### 7. Add Space Between Words

```cpp
if (!ans.empty()) {
    ans += " ";
}
```

We add a space only if the answer already contains a decrypted word.

This prevents an extra space at the beginning.

### 8. Add Decrypted Word

```cpp
ans += word;
```

Adds the decrypted word to the final answer.

### 9. Skip Space

```cpp
i++;
```

If another token exists, we skip the space and move to its first character.

---

# Detailed Dry Run

**Input:**

```cpp
s = "az#2 bcd#27";
```

Initially:

```text
ans = ""
i = 0
```

### Step 1: First Token

Current token:

```text
az#2
```

**Extract word:**

```cpp
while (i < s.size() && s[i] != '#')
```

Characters are extracted until `#`.

```text
word = "az"
```

**Skip `#`:**

```cpp
i++;
```

**Extract key:**

```text
key = 2
```

Apply modulo:

```text
key = 2 % 26 = 2
```

**Decrypt the word:**

| Character | Calculation | Result |
|---|---|---|
| a | (0 - 2 + 26) % 26 = 24 | y |
| z | (25 - 2 + 26) % 26 = 23 | x |

Decrypted word:

```text
yx
```

Update answer:

```text
ans = "yx"
```

Skip the space and move to the next token.

### Step 2: Second Token

Current token:

```text
bcd#27
```

**Extract word:**

```text
word = "bcd"
```

**Extract key:**

```text
key = 27
```

Apply modulo:

```text
key = 27 % 26 = 1
```

**Decrypt the word:**

| Character | Calculation | Result |
|---|---|---|
| b | (1 - 1 + 26) % 26 = 0 | a |
| c | (2 - 1 + 26) % 26 = 1 | b |
| d | (3 - 1 + 26) % 26 = 2 | c |

Decrypted word:

```text
abc
```

Update answer:

```text
ans = "yx abc"
```

No more characters are left.

**Final Output:**

```cpp
"yx abc"
```

---

# Important: Why Do We Use `key = key * 10 + (s[i] - '0')`?

This is an important concept for extracting numbers directly from strings.

Suppose:

```text
s = "word#135"
```

We don't know how many digits the key contains.

We extract each digit one by one:

| Digit | Calculation | Key |
|---|---|---:|
| 1 | 0 × 10 + 1 | 1 |
| 3 | 1 × 10 + 3 | 13 |
| 5 | 13 × 10 + 5 | 135 |

This technique is useful whenever you need to convert digits into an integer without using `stoi()`.

---

# Time and Space Complexity

Let `n` be the length of the input string.

**Time Complexity: O(n)**

- Each character is visited a constant number of times.
- Extracting words and keys takes O(n).
- Decrypting all characters takes O(n).

Overall: **O(n)**.

**Space Complexity: O(n)**

- `ans` stores the decrypted message.
- `word` temporarily stores an encrypted word.

Overall: **O(n)** auxiliary space.

---

# Pattern Recognition

| Concept | Purpose |
|---|---|
| String Traversal | Traverse the input using index `i` |
| While Loop | Extract words and keys |
| Number Extraction | Convert digits into an integer manually |
| Modulo `% 26` | Handle alphabet wrapping |
| Character Manipulation | Shift characters backward |
| String Concatenation | Build the final decrypted message |
