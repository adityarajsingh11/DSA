
# 📝 LeetCode 1332 - Remove Palindromic Subsequences

### Leetcode Link

[https://leetcode.com/problems/remove-palindromic-subsequences/](https://leetcode.com/problems/remove-palindromic-subsequences/)

### GFG Link

—

# Problem Statement

Humein ek string `s` di gayi hai jisme sirf **`a` aur `b`** characters hain.

Ek operation mein hum string ka koi bhi **palindromic subsequence** remove kar sakte hain.

Humein **minimum number of operations** find karni hain jisse string completely empty ho jaaye.

---

# Example

### Example 1

```text
s = "ababa"
```

`"ababa"` khud palindrome hai:

```text
a b a b a
↑       ↑
  ↑   ↑
    ↑
```

Isliye poori string ko ek hi operation mein remove kar sakte hain.

```text
"ababa"
   ↓ 1 operation
""
```

**Answer = 1**

---

### Example 2

```text
s = "abb"
```

Check:

```text
a b b
↑   ↑
a != b
```

Palindrome nahi hai.

Lekin 2 operations mein remove kar sakte hain:

```text
"abb"
 ↓
remove all 'a'
 ↓
"bb"
 ↓
remove all 'b'
 ↓
""
```

**Answer = 2**

---

# Core Concept ⭐

Is question ka main observation bahut simple hai:

> **Agar string palindrome hai → answer `1`**
>
> **Agar string palindrome nahi hai → answer `2`**

### Why maximum 2?

String mein sirf:

```text
'a' and 'b'
```

hain.

Hum:

```text
Operation 1 → saare 'a' remove
Operation 2 → saare 'b' remove
```

kar sakte hain.

Dono individual subsequences palindrome hote hain:

```text
aaaa → palindrome
bbbb → palindrome
```

Isliye maximum **2 operations** enough hain.

---

# Two Pointer Approach ⭐⭐

Palindrome check karne ke liye **two pointers** use karenge.

```text
s = "ababa"

i → a b a b a ← j
    ↑       ↑
```

Initially:

```cpp
i = 0;
j = s.size() - 1;
```

Phir:

```text
s[i] == s[j] ?
```

check karenge.

Agar equal:

```cpp
i++;
j--;
```

Agar kabhi unequal mil gaya:

```cpp
return 2;
```

Agar poori checking complete ho gayi:

```cpp
return 1;
```

---

# Code

```cpp
class Solution {
public:
    int removePalindromeSub(string s) {

        int i = 0;
        int j = s.size() - 1;

        // Check palindrome
        while (i < j) {

            if (s[i] != s[j])
                return 2;

            i++;
            j--;
        }

        return 1;
    }
};
```

---

# Code Explanation

### 1. Two pointers

```cpp
int i = 0;
int j = s.size() - 1;
```

`i` left side se start karega.

`j` right side se start karega.

---

### 2. Jab tak pointers cross nahi karte

```cpp
while (i < j)
```

Hum left aur right characters compare karenge.

---

### 3. Characters different hain

```cpp
if (s[i] != s[j])
    return 2;
```

Agar:

```text
s[i] != s[j]
```

to string palindrome nahi hai.

Since string contains only `a` and `b`, hum ise maximum 2 operations mein remove kar sakte hain.

Therefore:

```cpp
return 2;
```

---

### 4. Characters same hain

```cpp
i++;
j--;
```

Dono pointers andar move karenge.

```text
a b a b a
↑       ↑

  a b a
  ↑   ↑

    a
```

---

### 5. Complete palindrome

Agar loop ke andar kabhi mismatch nahi mila:

```cpp
return 1;
```

Matlab complete string palindrome hai.

---

# Dry Run

Let's take:

```text
s = "ababa"
```

Indexes:

```text
 0 1 2 3 4
 a b a b a
 ↑       ↑
 i       j
```

### Step 1

```text
s[i] = a
s[j] = a
```

Same.

```cpp
i++;
j--;
```

Now:

```text
 0 1 2 3 4
 a b a b a
   ↑   ↑
   i   j
```

---

### Step 2

```text
s[i] = b
s[j] = b
```

Same.

Move:

```text
 0 1 2 3 4
 a b a b a
     ↑
   i/j
```

---

### Step 3

```text
s[i] = a
s[j] = a
```

Same.

Now:

```text
i = 2
j = 2
```

Condition:

```cpp
i < j
2 < 2  → false
```

Loop ends.

No mismatch found.

```cpp
return 1;
```

### Answer:

```text
1
```

---

# Dry Run for `"abb"`

```text
 0 1 2
 a b b
 ↑   ↑
 i   j
```

First comparison:

```text
s[i] = a
s[j] = b
```

```text
a != b
```

Therefore:

```cpp
return 2;
```

### Answer:

```text
2
```

---

# Why We Don't Need to Actually Delete Anything?

Ye important observation hai.

Question minimum operations pooch raha hai, actual string modification nahi.

Hum bas ye determine kar rahe hain:

```text
Is entire string palindrome?
        ↓
      YES → 1
      NO  → 2
```

Isliye actual deletion perform karne ki zarurat nahi hai.

---

# Time Complexity

Two pointers poori string ko maximum ek baar traverse karte hain.

```text
Time:  O(n)
Space: O(1)
```
