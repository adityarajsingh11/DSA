# 📝 LeetCode 504 – Base 7

### Leetcode Links

[504. Base 7](https://leetcode.com/problems/base-7/)

### GFG Link
*No Link Found*


---

# Problem Statement

Given an integer `num`, convert it into its **Base 7 representation** and return the result as a string.

Base 7 uses only these digits:

```text
0, 1, 2, 3, 4, 5, 6
```

The input can be:
- Positive
- Negative
- Zero

### Examples

**Example 1:**

```cpp
Input: num = 100
Output: "202"
```

Explanation:

\[
100 = 2 \times 7^2 + 0 \times 7^1 + 2 \times 7^0
\]

Therefore, Base 7 representation is `"202"`.

**Example 2:**

```cpp
Input: num = -7
Output: "-10"
```

**Example 3:**

```cpp
Input: num = 0
Output: "0"
```

---

# Core Concept ⭐

Before solving, understand what Base 7 means.

We normally use the Decimal Number System (Base 10).

It contains digits:

```text
0, 1, 2, 3, 4, 5, 6, 7, 8, 9
```

But Base 7 contains only:

```text
0, 1, 2, 3, 4, 5, 6
```

### Base 10 vs Base 7

| Decimal (Base 10) | Base 7 |
|---:|---:|
| 7 | 10 |
| 14 | 20 |
| 21 | 30 |
| 49 | 100 |
| 100 | 202 |

For example:

\[
7_{10}=10_7
\]

This means decimal 7 is represented as 10 in Base 7.

---

# Approach – Repeated Division by 7

### Core Idea

To convert a decimal number into Base 7:

1. Divide the number by 7.
2. Store the remainder.
3. Update the number using integer division.
4. Repeat until the number becomes 0.
5. Reverse the collected remainders.

**Important:** Remainders are generated from right to left, so we reverse them to get the correct answer.

### Why do we use `% 7` and `/ 7`?

```cpp
int rem = n % 7;
```

Gives the remainder, which becomes the next Base 7 digit.

```cpp
n = n / 7;
```

Removes the digit that we have already extracted.

---

#  C++ Code 

```cpp
class Solution {
public:
    string convertToBase7(int num) {

        if (num == 0) {
            return "0";
        }

        bool negative = num < 0;

        long long n = abs((long long)num);

        string ans = "";

        while (n > 0) {

            int rem = n % 7;

            ans += to_string(rem);

            n = n / 7;
        }

        if (negative) {
            ans += '-';
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};
```

---

# Code Explanation Step by Step

### Step 1: Handle Zero

```cpp
if (num == 0) {
    return "0";
}
```

If the input is zero, directly return `"0"`.

Otherwise, the while loop would not execute and the answer would remain empty.

### Step 2: Check Negative Number

```cpp
bool negative = num < 0;
```

We store whether the original number is negative.

Example:

```cpp
num = -7;

negative = true;
```

Why?

Because we will perform the conversion using the positive value and add the negative sign at the end.

### Step 3: Convert to Positive Number

```cpp
long long n = abs((long long)num);
```

We convert the number into its absolute value.

Example:

```text
num = -7
n = 7
```

**Why use `long long`?**

Because negating the minimum possible `int` value can overflow an `int`. Converting to `long long` before applying `abs()` avoids that problem.

### Step 4: Initialize Answer

```cpp
string ans = "";
```

We store the Base 7 digits in this string.

Initially:

```text
ans = ""
```

### Step 5: Extract Remainder

```cpp
int rem = n % 7;
```

The remainder gives us the next Base 7 digit.

Example:

```text
100 % 7 = 2
```

Therefore:

```text
rem = 2
```

### Step 6: Add Remainder to String

```cpp
ans += to_string(rem);
```

We convert the remainder into a string and append it.

Example:

```text
ans = "2"
```

### Step 7: Divide Number by 7

```cpp
n = n / 7;
```

We remove the digit that has already been extracted.

Example:

```text
100 / 7 = 14
```

The loop continues until `n` becomes zero.

### Step 8: Add Negative Sign

```cpp
if (negative) {
    ans += '-';
}
```

If the original number was negative, we append `'-'`.

We append it before reversing because the entire string will be reversed in the next step.

### Step 9: Reverse the String

```cpp
reverse(ans.begin(), ans.end());
```

This is important because remainders are generated from the least significant digit to the most significant digit.

For example:

```text
Remainders = 2, 0, 2

ans = "202"
```

Here, reversing does not visibly change the string, but it is necessary in general.

---

# Detailed Dry Run – Example 1

**Input:**

```cpp
num = 100;
```

Initially:

```cpp
negative = false;
n = 100;
ans = "";
```

### Iteration 1

```cpp
rem = n % 7;
rem = 100 % 7;
rem = 2;
```

Add remainder:

```cpp
ans = "2";
```

Update number:

```cpp
n = 100 / 7;
n = 14;
```

### Iteration 2

```cpp
rem = 14 % 7;
rem = 0;
```

Add remainder:

```cpp
ans = "20";
```

Update number:

```cpp
n = 14 / 7;
n = 2;
```

### Iteration 3

```cpp
rem = 2 % 7;
rem = 2;
```

Add remainder:

```cpp
ans = "202";
```

Update number:

```cpp
n = 2 / 7;
n = 0;
```

Loop stops because `n = 0`.

### Final Step

Negative check:

```cpp
negative = false;
```

No negative sign is added.

Reverse:

```cpp
reverse(ans.begin(), ans.end());
```

```text
ans = "202"
```

**Final Output:**

```cpp
"202"
```

---

# Dry Run Table

Input:

```cpp
num = 100;
```

| Iteration | n | n % 7 (Remainder) | ans | n / 7 |
|---|---:|---:|---|---:|
| 1 | 100 | 2 | 2 | 14 |
| 2 | 14 | 0 | 20 | 2 |
| 3 | 2 | 2 | 202 | 0 |

Final:

```text
ans = "202"
```

---

# Another Dry Run – Negative Number

Input:

```cpp
num = -7;
```

### Initial Values

```cpp
negative = true;
n = 7;
ans = "";
```

### Iteration 1

```cpp
rem = 7 % 7;
rem = 0;
```

Add remainder:

```cpp
ans = "0";
```

Update:

```cpp
n = 7 / 7;
n = 1;
```

### Iteration 2

```cpp
rem = 1 % 7;
rem = 1;
```

Add remainder:

```cpp
ans = "01";
```

Update:

```cpp
n = 1 / 7;
n = 0;
```

Loop stops.

### Add Negative Sign

```cpp
ans += '-';
```

Now:

```text
ans = "01-"
```

### Reverse

```cpp
reverse(ans.begin(), ans.end());
```

Result:

```text
ans = "-10"
```

**Final Output:**

```cpp
"-10"
```

---

# Important Dry Run – Why Do We Reverse?

Consider:

```cpp
num = 10;
```

Division process:

| Iteration | n | Remainder |
|---|---:|---:|
| 1 | 10 | 3 |
| 2 | 1 | 1 |

We collect:

```text
ans = "31"
```

But the correct Base 7 representation is:

```text
13
```

Therefore:

```cpp
reverse(ans.begin(), ans.end());
```

Final:

```text
"13"
```

**Remember:** The first remainder is always the rightmost digit.

---

# Time and Space Complexity

Let `n` be the absolute value of the input number.

**Time Complexity: O(log₇ n)**

Every iteration divides the number by 7.

The number of iterations is proportional to the number of Base 7 digits.

**Space Complexity: O(log₇ n)**

We store the generated digits in a string.
