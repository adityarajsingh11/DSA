# 📝 LeetCode 8 - String to Integer (atoi)

### LeetCode Link

[8. String to Integer (atoi)](https://leetcode.com/problems/string-to-integer-atoi/)

### GFG Link

[Implement Atoi](https://www.geeksforgeeks.org/problems/implement-atoi/1)

---

# Problem Statement

Given a string `s`, convert it into an integer.

The conversion follows these rules:

1. Ignore **leading spaces**.
2. Check for an optional `+` or `-` sign.
3. Read digits until a non-digit character appears.
4. If no digit is found, return `0`.
5. If the number exceeds the integer range:

   * Return `INT_MAX` for positive overflow.
   * Return `INT_MIN` for negative overflow.

### Example

```text
s = "   -42"

Output = -42
```

Another example:

```text
s = "4193 with words"

Output = 4193
```

Because we stop when we reach the space after `4193`.

---

# Core Concept ⭐

This problem is mainly:

```text
String
 ↓
Skip spaces
 ↓
Check sign
 ↓
Read digits
 ↓
Build number
 ↓
Check overflow
```

The important formula for building the number is:

```cpp
ans = ans * 10 + num;
```

Example:

```text
"123"
```

Start:

```text
ans = 0
```

Read `1`:

```text
ans = 0 * 10 + 1
    = 1
```

Read `2`:

```text
ans = 1 * 10 + 2
    = 12
```

Read `3`:

```text
ans = 12 * 10 + 3
    = 123
```

---

# Full Code

```cpp
class Solution {
public:
    int myAtoi(string s) {

        if(s.size() == 0)
            return 0;

        // Remove leading white spaces
        int i = 0;

        while(i < s.size() && s[i] == ' ')
            i++;

        s = s.substr(i);

        // Reset index
        i = 0;

        // Check sign
        int sign = 1;

        if(i < s.size() && (s[i] == '-' || s[i] == '+')) {

            if(s[i] == '-')
                sign = -1;

            i++;
        }

        int ans = 0;

        // Read digits
        while(i < s.size() &&
              s[i] >= '0' &&
              s[i] <= '9') {

            int num = s[i] - '0';

            // Overflow check
            if(ans > (INT_MAX - num) / 10) {

                if(sign == 1)
                    return INT_MAX;
                else
                    return INT_MIN;
            }

            ans = ans * 10 + num;

            i++;
        }

        return ans * sign;
    }
};
```

---

# Step 1: Remove Leading Spaces

```cpp
int i = 0;

while(i < s.size() && s[i] == ' ')
    i++;
```

Suppose:

```text
s = "   123"
```

Initially:

```text
i = 0
```

We keep moving:

```text
" 123"
 ↑
```

then:

```text
" 123"
  ↑
```

then:

```text
" 123"
   ↑
```

Finally:

```text
" 123"
    ↑
    1
```

Now `i` points to `'1'`.

---

# Step 2: `substr(i)`

Your code does:

```cpp
s = s.substr(i);
```

Suppose:

```text
s = "   123"
i = 1
```

Then:

```cpp
s.substr(1)
```

gives:

```text
"123"
```

So now:

```text
s = "123"
```

and:

```cpp
i = 0;
```

is used to start scanning the new string.

### Note

`substr()` is not necessary for the problem. We could simply keep `i` at the correct position.

But your approach is valid.

---

# Step 3: Check Sign

```cpp
int sign = 1;
```

Initially assume positive.

Then:

```cpp
if(i < s.size() && (s[i] == '-' || s[i] == '+'))
```

checks whether the **first relevant character** is a sign.

### Example

```text
"+123"
```

```text
sign = 1
```

For:

```text
"-123"
```

```cpp
sign = -1;
```

Then:

```cpp
i++;
```

moves past the sign.

---

# Important ⭐

Sign is checked **only once**.

For:

```text
"12-34"
```

we read:

```text
12
```

and stop at:

```text
-
```

We don't treat `-` as another sign.

Similarly:

```text
"+-12"
```

First `+` is accepted as sign.

Then `-` is not a digit, so conversion stops.

---

# Step 4: Convert Character to Digit

Inside the loop:

```cpp
int num = s[i] - '0';
```

Example:

```text
s[i] = '7'
```

Then:

```text
'7' - '0' = 7
```

So character:

```text
'7'
```

becomes integer:

```text
7
```

---

# Step 5: Build the Number ⭐

```cpp
ans = ans * 10 + num;
```

Example:

```text
s = "123"
```

### First digit

```text
ans = 0

num = 1

ans = 0 * 10 + 1
    = 1
```

### Second digit

```text
ans = 1

num = 2

ans = 1 * 10 + 2
    = 12
```

### Third digit

```text
ans = 12

num = 3

ans = 12 * 10 + 3
    = 123
```

Final:

```text
ans = 123
```

---

# Step 6: Stop at Non-Digit

The loop condition is:

```cpp
while(i < s.size() &&
      s[i] >= '0' &&
      s[i] <= '9')
```

This means:

> Continue only while the current character is a digit.

Example:

```text
"4193 with words"
```

Processing:

```text
4 → ans = 4
1 → ans = 41
9 → ans = 419
3 → ans = 4193
```

Next character:

```text
' '
```

Space is not a digit.

So loop stops.

Return:

```text
4193
```

---

# Step 7: Overflow Check ⭐⭐⭐

This is the most important part of the problem.

Integer range:

```text
INT_MIN = -2147483648
INT_MAX =  2147483647
```

Suppose current:

```text
ans = 214748364
```

and next digit is:

```text
num = 8
```

Normally:

```text
ans * 10 + num

= 214748364 × 10 + 8
= 2147483648
```

But:

```text
2147483648 > INT_MAX
```

So it cannot be stored in an `int`.

That's why we check **before** doing:

```cpp
ans * 10 + num
```

---

# Overflow Formula ⭐

Your code:

```cpp
if(ans > (INT_MAX - num) / 10)
```

Let's understand it.

We want to safely calculate:

```text
ans * 10 + num
```

We need:

```text
ans * 10 + num <= INT_MAX
```

Move `num`:

```text
ans * 10 <= INT_MAX - num
```

Divide by `10`:

```text
ans <= (INT_MAX - num) / 10
```

Therefore, overflow happens when:

```text
ans > (INT_MAX - num) / 10
```

Exactly what your code checks.

---

# Why `(INT_MAX - num)`?

Suppose:

```text
INT_MAX = 2147483647
num = 8
```

Then:

```text
INT_MAX - num
= 2147483647 - 8
= 2147483639
```

Divide by 10:

```text
2147483639 / 10
= 214748363
```

If:

```text
ans > 214748363
```

then:

```text
ans * 10 + 8
```

will overflow.

---

# What Happens During Overflow?

```cpp
if(sign == 1)
    return INT_MAX;
else
    return INT_MIN;
```

### Positive

```text
"2147483648"
```

Result:

```text
2147483647
```

### Negative

```text
"-2147483649"
```

Result:

```text
-2147483648
```

---

# Dry Run

Let's take:

```text
s = "   -42"
```

### Step 1 — Skip spaces

```text
s = "   -42"
```

After skipping:

```text
i = 3
```

Then:

```cpp
s = s.substr(3);
```

Now:

```text
s = "-42"
```

Reset:

```text
i = 0
```


### Step 2 — Sign

```text
s[0] = '-'
```

Therefore:

```text
sign = -1
```

Move:

```text
i = 1
```


### Step 3 — Read `4`

```text
num = '4' - '0'
    = 4
```

```text
ans = 0 * 10 + 4
    = 4
```

### Step 4 — Read `2`

```text
num = 2
```

```text
ans = 4 * 10 + 2
    = 42
```


### Step 5 — Apply sign

```cpp
return ans * sign;
```

```text
42 × (-1)
= -42
```

Output:

```text
-42
```

---

# Another Dry Run

```text
s = "4193 with words"
```

| Character | `num` | `ans` |
| --------- | ----: | ----: |
| `4`       |     4 |     4 |
| `1`       |     1 |    41 |
| `9`       |     9 |   419 |
| `3`       |     3 |  4193 |
| space     |     — |  Stop |

Answer:

```text
4193
```

---

# Important Edge Cases

### 1. Only spaces

```text
"     "
```

No digit found:

```text
0
```

### 2. Sign only

```text
"+"
"-"
```

No digit:

```text
0
```

### 3. Number followed by words

```text
"123abc"
```

Answer:

```text
123
```

### 4. Words before number

```text
"abc123"
```

First character is not a digit/sign.

Answer:

```text
0
```

### 5. Overflow

```text
"999999999999999"
```

Answer:

```text
INT_MAX
```

if positive.

---


# Time Complexity ⏱️

Let `n = s.length()`.

**Time Complexity: `O(n)`**

**Space Complexity: `O(n)`** for your code because:

```cpp
s = s.substr(i);
```

creates a new string.

### Without `substr()`

If we simply keep the original string and move `i` forward, auxiliary space can be:

**`O(1)`**

So for **your exact code**:

```text
Time  → O(n)
Space → O(n)
```
