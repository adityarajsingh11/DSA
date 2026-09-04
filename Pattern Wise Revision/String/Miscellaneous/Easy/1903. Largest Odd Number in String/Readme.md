
# 📝 Leetcode 1903 - Largest Odd Number in String

### Leetcode Link

[LeetCode 1903 - Largest Odd Number in String](https://leetcode.com/problems/largest-odd-number-in-string/?utm_source=chatgpt.com)

### GFG Link

[GFG - Largest Odd Number in String](https://www.geeksforgeeks.org/problems/largest-odd-number-in-string/1?utm_source=chatgpt.com)

---

# Problem Statement

Hume ek string `num` di gayi hai jo ek **non-negative integer** ko represent karti hai.

Hume is string ka **largest-valued odd number** return karna hai.

Important:

* Hum string ke **starting se kuch digits remove** kar sakte hain.
* Result ek **substring/prefix** hona chahiye.
* Odd number ki last digit hamesha `1, 3, 5, 7, 9` honi chahiye.
* Agar koi odd number possible nahi hai → `""` return karo.

### Example 1

```text
Input:
num = "52"

Possible prefixes:
"5"  → odd
"52" → even

Answer:
"5"
```

### Example 2

```text
Input:
num = "35427"

Rightmost odd digit = 7

Answer:
"35427"
```

### Example 3

```text
Input:
num = "4206"

All digits are even.

Answer:
""
```

---

# Core Concept ⭐

### Main observation:

**Koi number odd tabhi hota hai jab uski LAST digit odd ho.**

Odd digits:

```text
1  3  5  7  9
```

Even digits:

```text
0  2  4  6  8
```

Ab hume **largest odd number** chahiye.

Suppose:

```text
num = 35420 7
          ↑
       rightmost odd
```

Agar hum `7` tak ka prefix lete hain:

```text
354207
```

Ye odd hai.

Agar rightmost odd digit ko choose nahi karte aur usse pehle wale odd digit tak jaate hain:

```text
354...
```

to number ki length chhoti ho jayegi.

### Therefore:

> **Right se first odd digit find karo aur us index tak ka complete prefix return kar do.**

---

# Why Right to Left? 🤔

Suppose:

```text
num = "35427"
```

Indexes:

```text
 index:  0 1 2 3 4
         ↓ ↓ ↓ ↓ ↓
num:     3 5 4 2 7
                 ↑
```

Right se check:

```text
7 → odd ✅
```

Mil gaya!

So simply:

```text
"35427"
```

return kar do.

---

# Code

```cpp
class Solution {
public:
    string largestOddNumber(string num) {

        int n = num.size();

        for(int i = n - 1; i >= 0; i--) {

            if((num[i] - '0') % 2 == 1) {
                return num.substr(0, i + 1);
            }

        }

        return "";
    }
};
```

---

# Code Explanation 🔍

## 1. String ki length

```cpp
int n = num.size();
```

Agar:

```text
num = "35427"
```

to:

```text
n = 5
```

Last index:

```text
n - 1 = 4
```

---

## 2. Right se left traversal

```cpp
for(int i = n - 1; i >= 0; i--)
```

Normally hum left → right jaate hain:

```text
0 → 1 → 2 → 3 → 4
```

Lekin yahan:

```text
4 → 3 → 2 → 1 → 0
```

kyunki hume **rightmost odd digit** chahiye.

---

## 3. Character ko digit mein convert karna

```cpp
num[i] - '0'
```

Suppose:

```cpp
num[i] = '7'
```

Then:

```cpp
'7' - '0' = 7
```

So:

```cpp
(num[i] - '0') % 2
```

se hum check kar sakte hain ki digit odd hai ya even.

---

## 4. Odd check

```cpp
if((num[i] - '0') % 2 == 1)
```

Example:

```text
7 % 2 = 1 → odd
5 % 2 = 1 → odd
4 % 2 = 0 → even
2 % 2 = 0 → even
```

Jaise hi odd digit milta hai, hum return kar dete hain.

---

# Most Important Part ⭐

```cpp
return num.substr(0, i + 1);
```

`substr(start, length)` hota hai.

Yahan:

```cpp
substr(0, i + 1)
```

means:

> index `0` se start karo aur `i+1` characters lo.

### Example

```text
num = "35427"

index:
  0 1 2 3 4
  3 5 4 2 7
          ↑
          i=4
```

Then:

```cpp
num.substr(0, 4+1)
```

```text
num.substr(0,5)
```

Output:

```text
"35427"
```

---

# Detailed Dry Run 🔥

Let's take:

```text
num = "35420"
```

### Step 1

```text
n = 5
```

Loop starts:

```text
i = n-1
i = 4
```

String:

```text
Index:  0 1 2 3 4
        3 5 4 2 0
                ↑
```

Check:

```text
0 % 2 = 0
```

Even ❌

Continue.

---

### Step 2

```text
i = 3
```

```text
Index:  0 1 2 3 4
        3 5 4 2 0
              ↑
```

Check:

```text
2 % 2 = 0
```

Even ❌

Continue.

---

### Step 3

```text
i = 2
```

```text
Index:  0 1 2 3 4
        3 5 4 2 0
            ↑
```

Check:

```text
4 % 2 = 0
```

Even ❌

Continue.

---

### Step 4

```text
i = 1
```

```text
Index:  0 1 2 3 4
        3 5 4 2 0
          ↑
```

Check:

```text
5 % 2 = 1
```

Odd ✅

So:

```cpp
return num.substr(0, 1 + 1);
```

```text
substr(0,2)
```

Output:

```text
"35"
```

### Final Answer

```text
35
```

---

# Another Dry Run

```text
num = "52"
```

```text
Index:  0 1
        5 2
          ↑
```

### i = 1

```text
2 % 2 = 0
```

Even ❌

### i = 0

```text
5 % 2 = 1
```

Odd ✅

Return:

```cpp
num.substr(0, 0 + 1)
```

```text
"5"
```

Answer:

```text
5
```

---

# What if there is NO Odd Digit?

Example:

```text
num = "24680"
```

Traversal:

```text
0 → even
8 → even
6 → even
4 → even
2 → even
```

Loop completely finish ho jayega.

Then:

```cpp
return "";
```

Answer:

```text
""
```

---

# Why Rightmost Odd Digit Gives Largest Number? ⭐⭐⭐

This is the main logic of the problem.

Suppose:

```text
num = "123450"
```

Odd digits:

```text
1
3
5
```

Rightmost odd digit is:

```text
5
```

So answer:

```text
"12345"
```

Compare with using an earlier odd digit:

```text
"123"
```

Clearly:

```text
12345 > 123
```

Because the number with more digits is larger here.

Therefore:

> **Rightmost odd digit gives the longest possible odd prefix, hence the largest possible odd number.**

---

# Why Don't We Check Every Substring? ❌

Naive approach would be:

```text
Generate every substring
        ↓
Check if it is odd
        ↓
Find maximum
```

This is unnecessary.

We know an odd number only depends on its **last digit**.

So instead:

```text
Right → Left
     ↓
Find first odd digit
     ↓
Return prefix
```

This makes the solution **O(n)**.

---

# Complexity Analysis

Let:

```text
n = num.size()
```

### Time Complexity

```text
O(n)
```

Worst case mein saare digits check karne pad sakte hain.

Example:

```text
246800000
```

No odd digit → complete traversal.

### Space Complexity

```text
O(1)
```

We only use:

```cpp
int n;
int i;
```

No extra data structure.
