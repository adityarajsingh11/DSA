
# 📝 Leetcode 1704 - Determine if String Halves Are Alike

### Leetcode Link

[LeetCode 1704 - Determine if String Halves Are Alike](https://leetcode.com/problems/determine-if-string-halves-are-alike/)


---

# Problem Statement

Hume ek string `s` di gayi hai.

String ko exactly **2 equal halves** mein divide karna hai:

```text
s = first half + second half
```

Hume check karna hai ki dono halves mein **vowels ki count equal hai ya nahi**.

Vowels:

```text
a, e, i, o, u
A, E, I, O, U
```

Agar dono halves mein vowels ki count same hai:

```text
true
```

Otherwise:

```text
false
```

### Important ⭐

Hume vowels ki **position** nahi dekhni.

Sirf:

```text
Number of vowels in first half
        ==
Number of vowels in second half
```

---

# Example 1

```text
Input:
s = "book"
```

String:

```text
 b  o  o  k
 ↑     ↑
first  second
half   half
```

First half:

```text
"bo"
```

Vowels:

```text
o → 1
```

Second half:

```text
"ok"
```

Vowels:

```text
o → 1
```

Therefore:

```text
1 == 1
```

Output:

```text
true
```

---

# Example 2

```text
Input:
s = "textbook"
```

Split:

```text
"text" + "book"
```

Actually for 8 characters:

```text
t e x t | b o o k
```

First half:

```text
"t e x t"
```

Vowels:

```text
e → 1
```

Second half:

```text
"b o o k"
```

Vowels:

```text
o, o → 2
```

Therefore:

```text
1 != 2
```

Output:

```text
false
```

---

# Core Concept ⭐

The main idea is very simple:

```text
String
   ↓
Find middle
   ↓
Divide into 2 halves
   ↓
Count vowels
   ↓
Compare counts
```

There are **two approaches** in your solutions.

### Method 1

Use two separate counters:

```text
countA → first half vowels
countB → second half vowels
```

Then:

```cpp
return countA == countB;
```

### Method 2 ⭐

Use only **one counter**:

```text
First half vowel  → count++
Second half vowel → count--
```

At the end:

```cpp
return count == 0;
```

Both are correct.

---

# Method 1 — Two Counters

Your first solution:

```cpp id="7j4c8u"
class Solution {
public:
    bool halvesAreAlike(string s) {

        int mid = s.size() / 2;

        // counting the vowel in both side 

        int countA = 0;
        for(int i = 0; i < mid; i++){
            char ch = s[i];

            if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U'){
                countA++;
            }
        }

        int countB = 0;
        for(int i = mid; i < s.size(); i++){
            char ch = s[i];

            if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U'){
                countB++;
            }
        }

        return countA == countB;
    }
};
```

---

# Method 1 Explanation 🔍

## Step 1: Find Middle

```cpp
int mid = s.size() / 2;
```

Suppose:

```text
s = "textbook"
```

Length:

```text
8
```

Therefore:

```text
mid = 8 / 2
    = 4
```

So:

```text
Index:   0 1 2 3 | 4 5 6 7
         t e x t | b o o k
                 ↑
                mid
```

First half:

```text
0 → 3
```

Second half:

```text
4 → 7
```

---

## Step 2: Count First Half

```cpp
int countA = 0;
```

Then:

```cpp
for(int i = 0; i < mid; i++)
```

Since:

```text
mid = 4
```

loop:

```text
i = 0
i = 1
i = 2
i = 3
```

So only first half is checked.

```text
t → consonant
e → vowel ✅
x → consonant
t → consonant
```

Therefore:

```text
countA = 1
```

---

## Step 3: Count Second Half

```cpp
int countB = 0;
```

Loop:

```cpp
for(int i = mid; i < s.size(); i++)
```

starts from:

```text
i = 4
```

and goes till:

```text
i = 7
```

So:

```text
b → consonant
o → vowel ✅
o → vowel ✅
k → consonant
```

Therefore:

```text
countB = 2
```

---

## Step 4: Compare

```cpp
return countA == countB;
```

Here:

```text
countA = 1
countB = 2
```

So:

```text
1 == 2 → false
```

Answer:

```text
false
```

---

# Detailed Dry Run — Method 1 🔥

Take:

```text
s = "book"
```

Length:

```text
n = 4
```

Middle:

```text
mid = 4/2 = 2
```

String:

```text
Index:    0   1 | 2   3
          b   o | o   k
              ↑
             mid
```

### First Half

```text
i = 0 → b → not vowel
i = 1 → o → vowel → countA++
```

So:

```text
countA = 1
```

### Second Half

```text
i = 2 → o → vowel → countB++
i = 3 → k → not vowel
```

So:

```text
countB = 1
```

Final:

```text
countA == countB
1 == 1
```

Therefore:

```text
true
```

---

# Method 2 — Single Counter ⭐⭐⭐

Your second solution:

```cpp id="4ayrku"
class Solution {
public:
    bool halvesAreAlike(string s) {

        int mid = s.size() / 2;
        int count = 0;

        for(int i = 0; i < s.size(); i++) {

            char ch = s[i];

            if(ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {

                if(i < mid)
                    count++;
                else
                    count--;
            }
        }

        return count == 0;
    }
};
```

This solution is more **compact and elegant**.

---

# Core Idea of Method 2 ⭐

Instead of maintaining:

```text
countA
countB
```

we maintain only:

```text
count
```

Rule:

```text
First half vowel
        ↓
     count++

Second half vowel
        ↓
     count--
```

At the end:

```text
count == 0
```

means:

```text
First half vowels = Second half vowels
```

---

# Why Does `count == 0` Work? 🤔

Suppose:

```text
First half has 3 vowels
Second half has 3 vowels
```

Then:

```text
count = +3 - 3
      = 0
```

So:

```text
count == 0 → true
```

Another example:

```text
First half = 2 vowels
Second half = 4 vowels
```

Then:

```text
count = +2 - 4
      = -2
```

Not zero:

```text
count != 0 → false
```

Therefore:

> **Difference ko track kar rahe hain. Agar final difference 0 hai, dono counts equal hain.**

---

# Most Important Part ⭐⭐⭐

```cpp
if(i < mid)
    count++;
else
    count--;
```

Suppose:

```text
s = "book"
mid = 2
```

Indexes:

```text
0 1 | 2 3
b o | o k
```

For vowel `o` at index `1`:

```text
1 < 2
```

So:

```text
count++
```

For vowel `o` at index `2`:

```text
2 < 2 → false
```

So:

```text
count--
```

Final:

```text
count = 1 - 1
      = 0
```

Therefore halves are alike.

---

# Detailed Dry Run — Method 2 🔥🔥

Take:

```text
s = "textbook"
```

String:

```text
Index:  0 1 2 3 | 4 5 6 7
        t e x t | b o o k
```

```text
mid = 4
count = 0
```

|  i | char | Vowel? |  Half  | Operation | count |
| -: | :--: | :----: | :----: | :-------: | ----: |
|  0 |   t  |    ❌   |  First |     —     |     0 |
|  1 |   e  |    ✅   |  First | `count++` |     1 |
|  2 |   x  |    ❌   |  First |     —     |     1 |
|  3 |   t  |    ❌   |  First |     —     |     1 |
|  4 |   b  |    ❌   | Second |     —     |     1 |
|  5 |   o  |    ✅   | Second | `count--` |     0 |
|  6 |   o  |    ✅   | Second | `count--` |    -1 |
|  7 |   k  |    ❌   | Second |     —     |    -1 |

Final:

```text
count = -1
```

Therefore:

```cpp
return count == 0;
```

```text
-1 == 0 → false
```

Answer:

```text
false
```

---

# Another Dry Run — Equal Vowels

```text
s = "book"
```

```text
Index:  0 1 | 2 3
        b o | o k
```

`mid = 2`

Initial:

```text
count = 0
```

### i = 0

```text
b
```

Not vowel.

```text
count = 0
```

### i = 1

```text
o
```

Vowel + first half:

```text
count++
```

```text
count = 1
```

### i = 2

```text
o
```

Vowel + second half:

```text
count--
```

```text
count = 0
```

### i = 3

```text
k
```

Not vowel.

Final:

```text
count = 0
```

Therefore:

```text
true
```

---

# Method 1 vs Method 2 🆚

| Feature            | Method 1 | Method 2      |
| ------------------ | -------- | ------------- |
| Counters           | 2        | **1**         |
| Loops              | 2        | **1**         |
| Time               | O(n)     | O(n)          |
| Space              | O(1)     | O(1)          |
| Easy to understand | ⭐⭐⭐⭐⭐    | ⭐⭐⭐⭐          |
| Code length        | More     | **Less**      |
| Interview          | Good     | **Excellent** |

### Which one should you use?

For **beginner understanding**:

```text
Method 1
```

is easier because clearly:

```text
countA = first half
countB = second half
```

But once concept samajh aa gaya:

```text
Method 2 ⭐
```

is better because it uses a **difference counter**.

---

# Important Pattern 🧠

Method 2 teaches an important DSA pattern:

## **Difference Counting**

Instead of:

```text
countA
countB
```

we can maintain:

```text
difference = countA - countB
```

So:

```text
First side  → +
Second side → -
```

At the end:

```text
difference == 0
```

means both sides are equal.

This pattern can be useful in many problems involving:

* Equal frequency
* Balanced counts
* Comparing two groups
* Matching quantities

---

# Why `i < mid`? 🤔

This condition divides the string.

```cpp
if(i < mid)
```

For:

```text
s.size() = 8
mid = 4
```

First half indexes:

```text
0 1 2 3
```

All satisfy:

```text
i < 4
```

Second half:

```text
4 5 6 7
```

Do not satisfy:

```text
i < 4
```

Therefore:

```text
i < mid
```

means **first half**.

And:

```cpp
else
```

means **second half**.

---

# Vowel Check 📌

Your condition:

```cpp
ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u' ||
ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U'
```

checks all 10 vowel characters.

You can also make a helper function:

```cpp
bool isVowel(char ch) {
    return ch == 'a' || ch == 'e' || ch == 'i' ||
           ch == 'o' || ch == 'u' ||
           ch == 'A' || ch == 'E' || ch == 'I' ||
           ch == 'O' || ch == 'U';
}
```

Then code becomes cleaner:

```cpp
if(isVowel(s[i])) {
    ...
}
```

But **your original code is completely valid** and beginner-friendly.

---

# Optimized/Clean Version ⭐

Once you understand both approaches, this is a cleaner version of Method 2:

```cpp
class Solution {
public:

    bool isVowel(char ch) {
        return ch == 'a' || ch == 'e' || ch == 'i' ||
               ch == 'o' || ch == 'u' ||
               ch == 'A' || ch == 'E' || ch == 'I' ||
               ch == 'O' || ch == 'U';
    }

    bool halvesAreAlike(string s) {

        int mid = s.size() / 2;
        int count = 0;

        for(int i = 0; i < s.size(); i++) {

            if(isVowel(s[i])) {

                if(i < mid)
                    count++;
                else
                    count--;
            }
        }

        return count == 0;
    }
};
```

---

# Complexity Analysis

Let:

```text
n = s.size()
```

### Method 1

First half traversal:

```text
O(n/2)
```

Second half traversal:

```text
O(n/2)
```

Together:

```text
O(n)
```

Space:

```text
O(1)
```

### Method 2

One traversal:

```text
O(n)
```

Only one counter:

```text
O(1)
```

So both:

```text
Time Complexity  = O(n)
Space Complexity = O(1)
```
