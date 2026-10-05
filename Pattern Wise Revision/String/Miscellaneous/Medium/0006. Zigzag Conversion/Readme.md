# 📝 LeetCode 6 - Zigzag Conversion

### LeetCode Link

[6. Zigzag Conversion](https://leetcode.com/problems/zigzag-conversion/)

### GFG Link

[Concatenation of Zig-Zag String in n Rows](https://www.geeksforgeeks.org/problems/concatenation-of-zig-zag-string-in-n-rows0308/1)

---

# Problem Statement

Given a string `s` and an integer `numRows`, write the characters of the string in a **zigzag pattern** on the given number of rows.

Then read the characters **row by row** to get the answer.

### Example

```text
s = "PAYPALISHIRING"
numRows = 3
```

Zigzag pattern:

```text
P       A       H       N
A   P   L   S   I   G
Y       I       R
```

Now read row by row:

```text
Row 1 → P A H N
Row 2 → A P L S I G
Row 3 → Y I R
```

Answer:

```text
"PAHNAPLSIIGYIR"
```

---

# Core Concept ⭐

## Pattern: **Zigzag / Cyclic Pattern + Index Jumping**

Your solution does **not actually create the 2D zigzag matrix**.

Instead, it directly calculates the positions of characters belonging to each row.

The most important formula is:

```cpp
jump = (numRows - 1) * 2;
```

This gives the **cycle length**.

---

# 🔥 Understanding the Jump

Suppose:

```text
numRows = 4
```

Then:

```cpp
jump = (4 - 1) * 2
     = 6
```

The zigzag looks like:

```text
P           H
A       G   I
Y   F       R
P           S
```

The complete cycle contains:

```text
4 rows down
+
3 rows up
=
7 positions
```

But the distance between characters in the **same row** is:

```text
2 × (numRows - 1)
= 6
```

Therefore:

```text
jump = 6
```

---

# Code

```cpp
class Solution {
public:

    string convert(string s, int numRows) {

        // Base case
        if(numRows == 1)
            return s;

        string ans = "";

        // Distance between same-row characters
        int jump = (numRows - 1) * 2;

        for(int i = 0; i < numRows; i++){

            for(int j = i; j < s.size(); j += jump){

                // Main vertical character
                ans += s[j];

                // Middle row character
                if(i > 0 && i < numRows - 1 &&
                   (j + jump - 2 * i) < s.size()) {

                    ans += s[j + jump - 2 * i];
                }
            }
        }

        return ans;
    }
};
```

---

## 1. Base Case ⭐

```cpp
if(numRows == 1)
    return s;
```

If there is only one row, there is no zigzag.

Example:

```text
s = "HELLO"
numRows = 1
```

Pattern:

```text
H E L L O
```

So answer is simply:

```text
HELLO
```


## 2. Calculate `jump`

```cpp
int jump = (numRows - 1) * 2;
```

This is the most important formula.

For example:

### `numRows = 3`

```text
jump = (3 - 1) × 2
     = 4
```

### `numRows = 4`

```text
jump = (4 - 1) × 2
     = 6
```

### `numRows = 5`

```text
jump = (5 - 1) × 2
     = 8
```

So:

```text
numRows     jump

2           2
3           4
4           6
5           8
```


## 3. Outer Loop

```cpp
for(int i = 0; i < numRows; i++)
```

This means:

> **Ek-ek row ko process karo.**

For:

```text
numRows = 4
```

we process:

```text
i = 0 → Row 0
i = 1 → Row 1
i = 2 → Row 2
i = 3 → Row 3
```

And because the problem asks us to read **row by row**, this directly builds the answer.


## 4. Inner Loop

```cpp
for(int j = i; j < s.size(); j += jump)
```

We start from:

```cpp
j = i
```

and then jump by:

```cpp
jump
```

Example:

```text
numRows = 3
jump = 4
```

### Row 0

```text
j = 0
j = 4
j = 8
j = 12
...
```

### Row 1

```text
j = 1
j = 5
j = 9
j = 13
...
```

### Row 2

```text
j = 2
j = 6
j = 10
j = 14
...
```

These are the **vertical/main characters** of each row.


## 5. Add Main Character

```cpp
ans += s[j];
```

This directly adds the character at index `j`.

Example:

```text
s = "PAYPALISHIRING"
```

For row 0:

```text
j = 0 → P
j = 4 → A
j = 8 → H
j = 12 → N
```

So:

```text
PAHN
```


## 6. Middle Row Character ⭐

This is the most important part of your code:

```cpp
if(i > 0 && i < numRows - 1 &&
   (j + jump - 2 * i) < s.size())
```

Why do we need this?

Because the **middle rows have two characters in every cycle**:

```text
Main character
     ↓
   middle
     ↑
Second character
```

For example, `numRows = 3`:

```text
P       A       H       N
A   P   L   S   I   G
Y       I       R
```

Row 1 has:

```text
A P L S I G
```

There are **two characters per cycle**.

## 7. Formula for Middle Character

```cpp
j + jump - 2 * i
```

This finds the second character of the same cycle.

For:

```text
numRows = 4
jump = 6
```

Suppose:

```text
i = 1
j = 1
```

Then:

```text
j + jump - 2*i
= 1 + 6 - 2
= 5
```

So row 1 gets:

```text
index 1
index 5
```

Then:

```text
j = 7
```

gets:

```text
7
11
```

and so on.

---

# Why `i > 0 && i < numRows - 1`?

Because the **first and last rows don't have middle/diagonal characters**.

### First row

```text
P       A       H
```

Only one character per cycle.

### Middle row

```text
A   P   L   S
```

Two characters per cycle.

### Last row

```text
Y       I       R
```

Only one character per cycle.

Therefore:

```cpp
i > 0
```

means:

> First row nahi.

And:

```cpp
i < numRows - 1
```

means:

> Last row nahi.

So condition:

```cpp
i > 0 && i < numRows - 1
```

means:

> **Only middle rows.**

---


# Dry Run

```text
s = "PAYPALISHIRING"
numRows = 3

jump = (3 - 1) * 2
     = 4
```

```text
Index:   0 1 2 3 4 5 6 7 8 9 10 11 12 13
String:  P A Y P A L I S H I  R  I  N  G
```


## Row 0

```text
i = 0
```

### Main positions

```text
j = 0  → P
j = 4  → A
j = 8  → H
j = 12 → N
```

Middle character nahi aayega because:

```cpp
i > 0
```

false hai.

```text
Row 0 = PAHN
```

## Row 1 ⭐

```text
i = 1
```
Main positions:

```text
j = 1 → A
j = 5 → L
j = 9 → I
j = 13 → G
```

#### Main + Middle:

### j = 1

Main:

```text
j = 1 → A
```

Middle:

```text
j + jump - 2*i

= 1 + 4 - 2
= 3

3 → P
```

So:

```text
A → P
```

### j = 5

Main:

```text
j = 5 → L
```

Middle:

```text
5 + 4 - 2
= 7

7 → S
```

So:

```text
L → S
```


### j = 9

Main:

```text
j = 9 → I
```

Middle:

```text
9 + 4 - 2
= 11

11 → I
```

So:

```text
I → I
```

### j = 13

Main:

```text
j = 13 → G
```

Middle:

```text
13 + 4 - 2
= 15
```

```text
15 < 14 ❌
```

So middle character nahi hai.

```text
G
```
### Row 1 Result

```text
A → P
L → S
I → I
G
```

Therefore:

```text
Row 1 = APLSIIG
```


## Row 2

```text
i = 2
```

Main positions:

```text
j = 2  → Y
j = 6  → I
j = 10 → R
```

Middle character nahi aayega because:

```cpp
i < numRows - 1
```

```text
2 < 2 ❌
```

Therefore:

```text
Row 2 = YIR
```

## 🔥 Final Dry Run

```text
Row 0 → PAHN
Row 1 → APLSIIG
Row 2 → YIR
```

Combine:

```text
PAHN + APLSIIG + YIR
```

```text
= PAHNAPLSIIGYIR
```

### Important pattern

```text
Middle Row:

j = 1  → Main A → Middle P
j = 5  → Main L → Middle S
j = 9  → Main I → Middle I
j = 13 → Main G → No middle
```

So code ka flow simply:

```text
s[j]                  → Main character
s[j + jump - 2*i]     → Middle character
```

**Main → Middle → Main → Middle → Main → Middle...**


---

# 📊 Index Visualization

For:

```text
s = PAYPALISHIRING
```

Index:

```text
0 1 2 3 4 5 6 7 8 9 10 11 12 13
P A Y P A L I S H I  R  I  N  G
```

With `numRows = 3`:

```text
Row 0 → 0 → 4 → 8 → 12
         P   A   H   N

Row 1 → 1 → 3 → 5 → 7 → 9 → 11 → 13
         A   P   L   S   I   I   G

Row 2 → 2 → 6 → 10
         Y   I   R
```

Then concatenate:

```text
Row 0 + Row 1 + Row 2

PAHN + APLSIIG + YIR

= PAHNAPLSIIGYIR
```

---

# ⭐ Important Observation

Your solution is **not using a matrix**.

A normal approach might create:

```text
P       A       H
A   P   L   S
Y       I
```

But your approach directly calculates indexes.

So:

```text
No 2D matrix
      ↓
No extra matrix space
      ↓
Direct index calculation
      ↓
Efficient solution
```

---

# ⏱️ Time Complexity

Every character is processed once.

**Time: `O(n)`**

where `n = s.length()`.

### Space Complexity

The output string itself takes `O(n)`.

**Auxiliary Space: `O(1)`**

**Output Space: `O(n)`**

---

# 🧠 Pattern Recognition

### Pattern: **Index Jumping / Mathematical Pattern**

When you see:

* String arranged in a repeating pattern
* Same positions repeat after a fixed distance
* You can calculate the next index mathematically

Think:

> **Find the cycle/jump and directly calculate indexes.**

Here:

```text
jump = 2 × (numRows - 1)
```

And middle-row second index:

```text
j + jump - 2*i
```
