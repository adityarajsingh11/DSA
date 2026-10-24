# 📝 LeetCode 242 - Valid Anagram

### LeetCode Link

[242. Valid Anagram](https://leetcode.com/problems/valid-anagram/)

### GFG Link

[Anagram](https://www.geeksforgeeks.org/problems/anagram-1587115620/1)

---

# 📌 Problem Statement

Given two strings `s` and `t`, check whether `t` is an **anagram** of `s`.

### What is an Anagram?

Two strings are anagrams if:

* They contain the **same characters**
* Each character appears the **same number of times**
* The order of characters can be different

### Example 1

```text
s = "anagram"
t = "nagaram"
```

Both contain:

```text
a → 3
n → 1
g → 1
r → 1
m → 1
```

Therefore:

```text
true
```

### Example 2

```text
s = "rat"
t = "car"
```

Frequency:

```text
s:
r → 1
a → 1
t → 1

t:
c → 1
a → 1
r → 1
```

`t` and `s` have different characters.

Therefore:

```text
false
```

---

# ⭐ Core Concept — Frequency Array

The main idea is:

> **Anagrams have exactly the same character frequencies.**

Since the problem contains lowercase English letters `a-z`, we only need an array of size `26`.

```cpp
vector<int> freq(26, 0);
```

Mapping:

```text
'a' → index 0
'b' → index 1
'c' → index 2
...
'z' → index 25
```

We get the index using:

```cpp
s[i] - 'a'
```

---

# 💡 Why `s[i] - 'a'`?

Suppose:

```text
s[i] = 'c'
```

ASCII values conceptually:

```text
'a' = 97
'c' = 99
```

Therefore:

```text
'c' - 'a'
= 99 - 97
= 2
```

So:

```cpp
freqS[s[i] - 'a']++;
```

means:

```text
freqS[2]++;
```

Similarly:

```text
'a' → 0
'b' → 1
'c' → 2
...
'z' → 25
```

---

# 💻 Code


```cpp id="9hj9x2"
class Solution {
public:
    bool isAnagram(string s, string t) {

        // Step 1: Length must be same
        if(s.size() != t.size())
            return false;

        // Step 2: Create frequency arrays
        vector<int> freqS(26, 0);
        vector<int> freqT(26, 0);

        // Count characters of s
        for(int i = 0; i < s.size(); i++) {
            freqS[s[i] - 'a']++;
        }

        // Count characters of t
        for(int i = 0; i < t.size(); i++) {
            freqT[t[i] - 'a']++;
        }

        // Step 3: Compare frequencies
        for(int i = 0; i < 26; i++) {

            if(freqS[i] != freqT[i])
                return false;
        }

        return true;
    }
};
```

---

# 🔍 Step-by-Step Explanation

## Step 1 — Check Length

```cpp
if(s.size() != t.size())
    return false;
```

Why?

Anagrams must contain exactly the same number of characters.

For example:

```text
"abc" → length 3
"abcd" → length 4
```

They can never be anagrams.

So we immediately return:

```text
false
```

This is an important **early condition**.

---

# Step 2 — Create Frequency Arrays

```cpp
vector<int> freqS(26, 0);
vector<int> freqT(26, 0);
```

Initially:

```text
freqS:
[0, 0, 0, 0, ... 0]

freqT:
[0, 0, 0, 0, ... 0]
```

There are 26 positions because there are 26 lowercase English letters.

---

# Step 3 — Count Characters of `s`

Suppose:

```text
s = "anagram"
```

We process:

```text
a → freqS[0]++
n → freqS[13]++
a → freqS[0]++
g → freqS[6]++
r → freqS[17]++
a → freqS[0]++
m → freqS[12]++
```

Final important frequencies:

```text
a → 3
g → 1
m → 1
n → 1
r → 1
```

---

# Step 4 — Count Characters of `t`

Suppose:

```text
t = "nagaram"
```

We get:

```text
n → 1
a → 3
g → 1
r → 1
m → 1
```

So the frequencies are the same.

---

# Step 5 — Compare Both Arrays

```cpp
for(int i = 0; i < 26; i++) {

    if(freqS[i] != freqT[i])
        return false;
}
```

We compare:

```text
freqS        freqT

a → 3        a → 3   ✓
b → 0        b → 0   ✓
c → 0        c → 0   ✓
...
g → 1        g → 1   ✓
...
m → 1        m → 1   ✓
...
```

Everything matches.

Therefore:

```cpp
return true;
```

---

# 🔄 Detailed Dry Run

Let's take:

```text
s = "anagram"
t = "nagaram"
```

### Frequency of `s`

| Character | Frequency |
| --------- | --------: |
| a         |         3 |
| g         |         1 |
| m         |         1 |
| n         |         1 |
| r         |         1 |

### Frequency of `t`

| Character | Frequency |
| --------- | --------: |
| a         |         3 |
| g         |         1 |
| m         |         1 |
| n         |         1 |
| r         |         1 |

Comparison:

```text
a: 3 == 3 ✓
g: 1 == 1 ✓
m: 1 == 1 ✓
n: 1 == 1 ✓
r: 1 == 1 ✓
```

Final:

```text
true
```

---

# ❌ Dry Run — Not Anagram

```text
s = "rat"
t = "car"
```

Frequency:

```text
s:
a → 1
r → 1
t → 1
```

```text
t:
a → 1
c → 1
r → 1
```

Comparison:

```text
a → 1 == 1 ✓
c → 0 != 1 ❌
```

Immediately:

```cpp
return false;
```

---

# ⭐ Important Pattern — Frequency Array

This is one of the **most important string patterns** for placements.

Whenever you see:

* Anagram
* Character frequency
* Duplicate characters
* Common characters
* Permutation
* Character counting

Think:

```text
String
   ↓
Frequency Array
   ↓
Count each character
   ↓
Compare / Check
```

For lowercase letters:

```cpp
vector<int> freq(26, 0);
```

For ASCII characters:

```cpp
int freq[256] = {0};
```

---

# 🧠 Why Two Arrays?

Your solution uses:

```cpp
vector<int> freqS(26, 0);
vector<int> freqT(26, 0);
```

This is very easy to understand:

```text
s → freqS
t → freqT
     ↓
compare
```

There is also an optimized approach using **one frequency array**:

```cpp
int freq[26] = {0};

for(char ch : s)
    freq[ch - 'a']++;

for(char ch : t)
    freq[ch - 'a']--;

for(int i = 0; i < 26; i++)
    if(freq[i] != 0)
        return false;

return true;
```

Here:

```text
s character → +1
t character → -1
```

If they are anagrams, everything finally becomes `0`.

But for learning, **your two-array approach is simpler and perfectly valid.**

---

# ⏱️ Complexity

Let:

```text
n = length of string
```

### Time Complexity

```text
O(n)
```

We count both strings:

```text
O(n) + O(n)
```

and compare only 26 positions:

```text
O(26)
```

Overall:

```text
O(n)
```

### Space Complexity

```text
O(1)
```

because both arrays always contain only 26 elements.


---
---
---

### Method 2 — Single Frequency Array

Instead of creating **two frequency arrays**, we use **one `freq[26]` array**.

* Traverse `s` → **increase** frequency: `freq[s[i]-'a']++`
* Traverse `t` → **decrease** frequency: `freq[t[i]-'a']--`
* Finally, every frequency should be `0`.
* If any value is not `0` → strings are **not anagrams**.

```text
s = "anagram"
→ frequency +1

t = "nagaram"
→ frequency -1

Same characters + same frequency
→ all values become 0
→ Anagram ✅
```

**Why this works?**

```text
s:  a appears 3 times → +3
t:  a appears 3 times → -3

+3 - 3 = 0
```

### Complexity

* **Time:** O(n)
* **Space:** O(1) — fixed-size frequency array

