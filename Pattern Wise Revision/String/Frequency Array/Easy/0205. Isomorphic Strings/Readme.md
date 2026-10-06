# 📝 LeetCode 205 - Isomorphic Strings

### LeetCode Link

[205. Isomorphic Strings](https://leetcode.com/problems/isomorphic-strings/)

### GFG Link

[Isomorphic Strings](https://www.geeksforgeeks.org/problems/isomorphic-strings-1587115620/1)

---

# Problem Statement

Given two strings `s` and `t`, determine whether they are **isomorphic**.

Two strings are isomorphic if:

* Every character of `s` can be mapped to **exactly one** character of `t`.
* The mapping must remain **consistent** throughout the strings.
* Two different characters of `s` cannot map to the same character of `t`.

### Example 1

```text
s = "egg"
t = "add"

e → a
g → d
g → d

✅ Isomorphic
```

### Example 2

```text
s = "foo"
t = "bar"

f → b
o → a
o → r   ❌

Same character 'o' is trying to map to different characters.

❌ Not Isomorphic
```

### Example 3

```text
s = "ab"
t = "aa"

a → a
b → a   ❌

Two different characters cannot map to the same character.

❌ Not Isomorphic
```

---

# Core Concept ⭐

## Two-Way Character Mapping

The main idea is:

> **`s → t` mapping bhi check karo aur `t → s` mapping bhi check karo.**

Isliye hum **2 arrays** use karenge:

```cpp
vector<int> mapS(256, -1);
vector<int> mapT(256, -1);
```

### `mapS`

Stores:

```text
character of s → character of t
```

Example:

```text
s = "egg"
t = "add"

mapS:
e → a
g → d
```

### `mapT`

Stores reverse mapping:

```text
character of t → character of s
```

```text
mapT:
a → e
d → g
```

This reverse mapping is important to prevent:

```text
a → x
b → x
```

Because two different characters cannot map to the same character.

---

# Code

```cpp
class Solution {
public:
    bool isIsomorphic(string s, string t) {

        if(s.size() != t.size())
            return false;

        vector<int> mapS(256, -1);
        vector<int> mapT(256, -1);

        for(int i = 0; i < s.size(); i++) {

            char c1 = s[i];
            char c2 = t[i];

            // First time mapping
            if(mapS[c1] == -1 && mapT[c2] == -1) {

                mapS[c1] = c2;
                mapT[c2] = c1;
            }

            // Mapping already exists
            else {

                if(mapS[c1] != c2 || mapT[c2] != c1) {
                    return false;
                }
            }
        }

        return true;
    }
};
```

---

# Code Explanation

## 1. Length Check

```cpp
if(s.size() != t.size())
    return false;
```

Isomorphic strings must have the same length.

```text
"egg" → 3
"add" → 3 ✅

"egg" → 3
"abcd" → 4 ❌
```



## 2. Create Two Mapping Arrays

```cpp
vector<int> mapS(256, -1);
vector<int> mapT(256, -1);
```

Initially:

```text
-1 = No mapping yet
```

Why `256`?

Because we are using character values as indexes and covering the standard ASCII character range.


## 3. Traverse Both Strings

```cpp
for(int i = 0; i < s.size(); i++)
```

At every index:

```cpp
char c1 = s[i];
char c2 = t[i];
```

For example:

```text
s = "egg"
t = "add"

i = 0
c1 = 'e'
c2 = 'a'
```

We need to check whether:

```text
e ↔ a
```

is valid.


## 4. First-Time Mapping

```cpp
if(mapS[c1] == -1 && mapT[c2] == -1)
```

This means:

```text
s character has no mapping
AND
t character also has no mapping
```

So we can safely create the mapping.

```cpp
mapS[c1] = c2;
mapT[c2] = c1;
```

Example:

```text
e → a

mapS[e] = a
mapT[a] = e
```



## 5. Consistency Check ⭐

If mapping already exists:

```cpp
else {
    if(mapS[c1] != c2 || mapT[c2] != c1)
        return false;
}
```

Suppose:

```text
s = "foo"
t = "bar"
```

At first:

```text
f → b
```

Then:

```text
o → a
```

At index 2:

```text
o → r
```

But we already have:

```text
o → a
```

So:

```cpp
mapS['o'] != 'r'
```

Therefore:

```text
❌ false
```

---

# Dry Run ⭐

## Example: `s = "egg", t = "add"`

### Initial

```text
mapS = all -1
mapT = all -1
```

### i = 0

```text
c1 = e
c2 = a
```

Both are unmapped.

Create:

```text
e → a
a → e
```


### i = 1

```text
c1 = g
c2 = d
```

Both are unmapped.

Create:

```text
g → d
d → g
```


### i = 2

```text
c1 = g
c2 = d
```

Already mapped:

```text
g → d
d → g
```

Check:

```text
mapS[g] == d ✅
mapT[d] == g ✅
```

Continue.

### Final

```text
true
```

---

# Important Case ⭐

## Why do we need `mapT`?

Consider:

```text
s = "ab"
t = "aa"
```

At index 0:

```text
a → a
```

At index 1:

```text
b → a
```

If we only check:

```text
s → t
```

we might incorrectly allow:

```text
a → a
b → a
```

But this is invalid because **two different characters cannot map to the same character**.

`mapT` catches this.

```text
a → a
b → a ❌
```

So:

```cpp
mapT['a'] = 'a'  Phele hi map kr diya h 
```

but for `b → a`:

```cpp
mapT['a'] != 'b'  Ab a b se map nhi ho skta hai
```

Therefore:

```text
false
```

---

# Why `||` in Consistency Check?

```cpp
if(mapS[c1] != c2 || mapT[c2] != c1)
```

We need **both mappings to be correct**.

```text
s → t ✅
t → s ✅
```

Only then mapping is valid.

If either one fails:

```text
❌ return false
```

---

# Visual Understanding

For:

```text
s = "paper"
t = "title"
```

Mapping:

```text
p ─────→ t
a ─────→ i
p ─────→ t
e ─────→ l
r ─────→ e
```

Reverse:

```text
t ─────→ p
i ─────→ a
l ─────→ e
e ─────→ r
```

Everything remains consistent.

```text
paper
 ↓↓↓↓↓
title

✅ Isomorphic
```

---

# Pattern Recognition 🧠

This question uses:

### **Hashing / Frequency Array + Two-Way Mapping**

Whenever you see:

* character-to-character mapping
* same pattern in two strings
* mapping must be consistent
* one character cannot map to multiple characters
* two characters cannot map to the same character

Think:

> **Two-way mapping**

```text
s → t
t → s
```

---

# Complexity

Let `n = s.size()`.

**Time Complexity:** `O(n)`

We traverse the strings once.

**Space Complexity:** `O(1)`

Because the mapping arrays have fixed size `256`.



---
---
---


## 🔹 Vector Mapping using ASCII

```text
Character
   ↓
ASCII Value
   ↓
Vector Index
   ↓
Mapped Character ka ASCII
```

### Example: `a → c`

```text
'a' = 97              'c' = 99

       mapS
        ↓
Index:  97
        │
        ▼
Value:  99

        97 → 99
         a → c
```

So:

```cpp
mapS['a'] = 'c';
```

Internally:

```cpp
mapS[97] = 99;
```

### 🔁 Agar `a` dobara aaye

```text
'a' → 97 → mapS[97] → 99 → 'c'

97 already contains 99
        ↓
Check: 99 == current character?
        ↓
       YES ✅
```

### Two Vectors

```text
mapS :  s → t

'a' (97) ─────→ 'c' (99)
       mapS[97] = 99


mapT :  t → s

'c' (99) ─────→ 'a' (97)
       mapT[99] = 97
```

⭐ **Remember:** `vector<int>(256, -1)` → ASCII value is used as the **index**, and the mapped character's ASCII value is stored as the **value**.

