# 📝 GFG — Recursively Remove All Adjacent Duplicates

### GFG Link

[Recursively Remove All Adjacent Duplicates](https://www.geeksforgeeks.org/problems/recursively-remove-all-adjacent-duplicates0744/1)

---

# Problem Statement

Given a string `s`, remove **all adjacent duplicate characters recursively** until no adjacent duplicate characters are left.

### Important

In this problem, if multiple same characters are together, the **entire group is removed**.

For example:

```text
bbb → ""
```

Not:

```text
bbb → b
```

If the resultant string becomes empty, return an empty string.

---

# ⭐ Core Concept

## Repeated Scanning + Adjacent Duplicate Group Removal

The main idea is:

```text
String
  ↓
Find adjacent duplicate group
  ↓
Remove the complete group
  ↓
New string can create another duplicate
  ↓
Repeat
  ↓
No duplicates left
```

Tumhare solution mein recursion ki jagah:

```cpp
while(changed)
```

use karke same process repeatedly perform kiya gaya hai.

---

# 🔥 Important Difference: GFG vs LeetCode 1047

Ye difference **bahut important** hai.

## LeetCode 1047

LeetCode mein duplicate **pair** remove hota hai.

Example:

```text
abccbccba
```

First:

```text
ab(cc)b(cc)ba
```

Remove `cc`:

```text
abbba
```

Then `bb` remove:

```text
aba
```

So:

```text
LeetCode 1047
"abccbccba" → "aba"
```

## GFG Recursive Remove

GFG mein **complete adjacent duplicate group** remove hota hai.

```text
abccbccba
```

### Step 1

```text
ab(cc)b(cc)ba
```

Remove both `cc` groups:

```text
abbba
```

### Step 2

Now:

```text
a(bbb)a
```

Complete `bbb` group remove:

```text
aa
```

### Step 3

Now:

```text
(aa)
```

Remove:

```text
""
```

### Final:

```text
""
```

### ⭐ Remember

```text
LeetCode 1047:
bbb → b

GFG:
bbb → ""
```

---

#  Solution

```cpp
class Solution {
public:
    string removeUtil(string &s) {

        bool changed = true;

        while (changed) {

            changed = false;
            string result = "";

            for (int i = 0; i < s.size(); i++) {

                if (i < s.size() - 1 && s[i] == s[i + 1]) {

                    // Duplicate group found
                    changed = true;

                    while (i < s.size() - 1 && s[i] == s[i + 1]) {
                        i++;
                    }

                } 
                else {
                    result.push_back(s[i]);
                }
            }

            s = result;
        }

        return s;
    }
};
```

---

# 🔍 Code Explanation

## 1. `changed`

```cpp
bool changed = true;
```

Initially `true` rakha hai taaki `while` loop ek baar execute ho.

`changed` batata hai:

> Kya current round mein koi duplicate mila aur remove hua?


## 2. `while(changed)`

```cpp
while (changed)
```

Jab tak duplicate mil rahe hain, process repeat hota rahega.

Example:

```text
abbba
 ↓
aa
 ↓
""
```

Isliye ek single pass enough nahi hai.

## 3. Reset `changed`

```cpp
changed = false;
```

Har new round ke start mein assume karte hain:

```text
No duplicate found
```

Agar duplicate milta hai:

```cpp
changed = true;
```



## 4. Temporary string

```cpp
string result = "";
```

Current round ke baad jo characters bachenge, unko `result` mein store karenge.


## 5. Find duplicate

```cpp
if (i < s.size() - 1 && s[i] == s[i + 1])
```

Yahan do conditions hain.

### First:

```cpp
i < s.size() - 1
```

Check karta hai ki `i+1` valid index hai.

### Second:

```cpp
s[i] == s[i+1]
```

Check karta hai ki current aur next character same hain.


## 6. Complete duplicate group skip

```cpp
while (i < s.size() - 1 && s[i] == s[i + 1]) {
    i++;
}
```

Ye **sirf 2 characters nahi**, balki poora duplicate group skip karta hai.

Example:

```text
s = "aaabc"
```

At first:

```text
a == a
```

Inner loop chalega:

```text
a a a
↑ ↑ ↑
```

Teeno `a` skip ho jayenge.

So:

```text
aaabc
↓↓↓
bc
```


## 7. Unique character ko save karo

```cpp
else {
    result.push_back(s[i]);
}
```

Agar current character kisi adjacent duplicate group ka part nahi hai, to usko `result` mein add kar do.

## 8. Update string

```cpp
s = result;
```

Current round complete hone ke baad:

```text
old string
    ↓
duplicate groups removed
    ↓
  result
    ↓
becomes new s
```

Phir `while` next round check karta hai.

---

# Dry Run

Input:

```text
s = "abccbccba"
```

## Round 1

```text
abccbccba
```

Duplicate groups:

```text
ab(cc)b(cc)ba
```

Remove:

```text
abbba
```

So:

```text
result = "abbba"
changed = true
```

Update:

```cpp
s = "abbba";
```


## Round 2

Current:

```text
abbba
```

Duplicate group:

```text
a(bbb)a
```

Complete `bbb` remove:

```text
aa
```

So:

```text
result = "aa"
changed = true
```

Update:

```cpp
s = "aa";
```


## Round 3

Current:

```text
aa
```

Duplicate group:

```text
(aa)
```

Remove:

```text
""
```

So:

```text
result = ""
changed = true
```

Update:

```cpp
s = "";
```

---

## Round 4

Now:

```text
s = ""
```

No characters to process.

Therefore:

```cpp
changed = false;
```

Loop stops.

Final:

```text
""
```

---

# ⭐ Why `while` is Required?

Because **one removal can create another adjacent duplicate**.

Example:

```text
abccbccba
```

First removal:

```text
abbba
```

But now:

```text
bbb
```

has become a duplicate group.

After removing:

```text
aa
```

Again a duplicate is created.

Therefore:

```text
Round 1 → abccbccba → abbba
Round 2 → abbba → aa
Round 3 → aa → ""
```

This is the main reason for:

```cpp
while(changed)
```

---

# 🧠 Pattern Recognition

Whenever a question says:

> Remove adjacent duplicates **recursively** until no duplicates remain.

Think:

```text
Adjacent Duplicate
        ↓
Remove complete group
        ↓
New duplicates may form
        ↓
Repeat
```

### Pattern:

**Repeated Scanning + Simulation**

Your solution implements this using:

```cpp
while(changed)
```

---

# ⚠️ Why Not Your LeetCode Stack Solution?

Your LeetCode solution was:

```cpp
if(!ans.empty() && ans.back() == s[i])
    ans.pop_back();
else
    ans.push_back(s[i]);
```

That treats the problem as **pair cancellation**.

For:

```text
bbb
```

it does:

```text
bb → remove
↓
b remains
```

But GFG requires:

```text
bbb → remove entire group
```

Therefore the simple LeetCode stack solution **does not solve this exact GFG problem**.

---

# ⏱️ Complexity

Let `n` be the length of the string.

### Time Complexity

```text
O(n²) worst case
```

Because multiple rounds can scan the string again.

### Space Complexity

```text
O(n)
```

because of the temporary:

```cpp
string result;
```
