# 📝 LeetCode 13 - Roman to Integer

### LeetCode Link

[13. Roman to Integer](https://leetcode.com/problems/roman-to-integer/)

### GFG Link

[Roman Number to Integer](https://www.geeksforgeeks.org/problems/roman-number-to-integer3201/1)

---

# Problem Statement

Given a Roman numeral string `s`, convert it into an integer.

Roman symbols have these values:

| Symbol | Value |
| :----: | ----: |
|    I   |     1 |
|    V   |     5 |
|    X   |    10 |
|    L   |    50 |
|    C   |   100 |
|    D   |   500 |
|    M   |  1000 |

### Important Rule ⭐

Normally, Roman values are **added**:

```text
VI = 5 + 1 = 6
XII = 10 + 1 + 1 = 12
```

But when a **smaller value comes before a larger value**, we **subtract** it:

```text
IV = 5 - 1 = 4
IX = 10 - 1 = 9
XL = 50 - 10 = 40
```

So the main logic is:

```text
current < next → subtract current
current >= next → add current
```

---

# Core Concept ⭐

## Pattern: **String Traversal + Mapping + Comparison**

We traverse the Roman string from **left to right**.

For every character:

```text
current character
       ↓
convert to value
       ↓
compare with next character
       ↓
  current < next ?
   ↙          ↘
 YES          NO
subtract     add
```

### Example

```text
MCMIV
```

Values:

```text
M     C   M   I  V
1000 100 1000 1  5
```

Compare adjacent values:

```text
1000 > 100  → +1000
100 < 1000  → -100
1000 > 1    → +1000
1 < 5       → -1
last V      → +5
```

Therefore:

```text
1000 - 100 + 1000 - 1 + 5
= 1904
```

---

# Code

```cpp
class Solution {
public:

    int num(char c){

        if(c == 'I')
            return 1;

        else if(c == 'V')
            return 5;

        else if(c == 'X')
            return 10;

        else if(c == 'L')
            return 50;

        else if(c == 'C')
            return 100;

        else if(c == 'D')
            return 500;

        else if(c == 'M')
            return 1000;

        return 0;
    }

    int romanToInt(string s) {

        int sum = 0;
        int index = 0;

        while(index < s.size() - 1){

            if(num(s[index]) < num(s[index + 1]))
                sum = sum - num(s[index]);

            else
                sum = sum + num(s[index]);

            index++;
        }

        // Last element has no next element to compare
        sum = sum + num(s[s.size() - 1]);

        return sum;
    }
};
```

---

# Code Explanation

## 1. `num()` function

```cpp
int num(char c)
```

This function converts a Roman character into its integer value.

For example:

```text
num('I') → 1
num('V') → 5
num('X') → 10
num('M') → 1000
```

So:

```cpp
num(s[index])
```

means:

> Current Roman character ki value nikalo.



## 2. `sum` and `index`

```cpp
int sum = 0;
int index = 0;
```

* `sum` → final answer build karega
* `index` → current character ko point karega


## 3. Why `s.size() - 1`?

```cpp
while(index < s.size() - 1)
```

Because inside the loop we are checking:

```cpp
s[index + 1]
```

So we need a **next character**.

For example:

```text
s = "MCMIV"

index = 0 → compare M with C
index = 1 → compare C with M
index = 2 → compare M with I
index = 3 → compare I with V
```

At:

```text
index = 4 → V
```

there is **no next character**.

That's why we stop at:

```cpp
index < s.size() - 1
```

## 4. Main Condition ⭐

```cpp
if(num(s[index]) < num(s[index + 1]))
```

This is the most important line.

If:

```text
current < next
```

then subtract current.

### Example: `IV`

```text
I = 1
V = 5
```

Since:

```text
1 < 5
```

we do:

```cpp
sum -= 1;
```

So:

```text
-1
```

Then last `V` is added:

```text
-1 + 5 = 4
```

## 5. Otherwise Add

```cpp
else
    sum = sum + num(s[index]);
```

Example:

```text
VI
```

```text
V = 5
I = 1
```

Since:

```text
5 < 1 ❌
```

we add:

```text
+5
```

Then last `I`:

```text
+1
```

Final:

```text
6
```

## 6. Why Add Last Element Separately?

```cpp
sum = sum + num(s[s.size() - 1]);
```

This is an important part of your approach.

Inside the loop we always do:

```cpp
num(s[index + 1])
```

So the last character cannot be processed inside the loop because it has **no next character**.

Example:

```text
IV
```

Loop processes:

```text
I → compare with V
```

But:

```text
V → no next character
```

Therefore:

```cpp
sum += num(s[s.size() - 1]);
```

adds the final `V`.

---

# 🔍 Dry Run

Let's take:

```text
s = "MCMIV"
```

Values:

```text
M = 1000
C = 100
M = 1000
I = 1
V = 5
```

### Dry Run Table

| Index | Current | Current Value | Next | Next Value | Action       |  Sum |
| ----: | :-----: | ------------: | :--: | ---------: | :----------- | ---: |
|     0 |    M    |          1000 |   C  |        100 | Add 1000     | 1000 |
|     1 |    C    |           100 |   M  |       1000 | Subtract 100 |  900 |
|     2 |    M    |          1000 |   I  |          1 | Add 1000     | 1900 |
|     3 |    I    |             1 |   V  |          5 | Subtract 1   | 1899 |

Loop ends.

Now last character:

```text
V = 5
```

Add:

```text
1899 + 5 = 1904
```

### Final Answer

```text
1904
```

---

# ⭐ Another Simple Example

### `IX`

```text
I = 1
X = 10
```

Comparison:

```text
1 < 10
```

Therefore:

```text
sum = -1
```

Last element:

```text
+10
```

Final:

```text
-1 + 10 = 9
```

---

# 🧠 Why This Works?

Roman numerals follow one simple rule:

```text
Smaller before larger → SUBTRACT

Larger/equal before smaller → ADD
```

Examples:

```text
VI
5 > 1
→ +5 +1
→ 6
```

```text
IV
1 < 5
→ -1 +5
→ 4
```

```text
XIV
10 > 1
1 < 5

→ +10 -1 +5
→ 14
```

---

# 🔥 Pattern Recognition

### Pattern: **Adjacent Comparison**

Whenever a problem asks you to:

* Traverse a string
* Compare current element with next element
* Take different action based on comparison

Think:

> **Adjacent Element Comparison**

Here it is combined with:

> **Character → Value Mapping**

So the complete pattern is:

**String Traversal + Mapping + Adjacent Comparison**

---

# ⏱️ Complexity

Let `n = s.length()`.

**Time:** `O(n)`

**Space:** `O(1)`

Only a few integer variables are used.
