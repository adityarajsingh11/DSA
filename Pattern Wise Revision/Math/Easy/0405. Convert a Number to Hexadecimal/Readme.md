# 📝 LeetCode 405 – Convert a Number to Hexadecimal

### Leetcode Links

[405. Convert a Number to Hexadecimal](https://leetcode.com/problems/convert-a-number-to-hexadecimal/)

### GFG Link
[Program for Decimal to Hexadecimal Conversion](https://www.geeksforgeeks.org/problems/convert-to-hexadecimal--122416/1)

---

# Problem Statement

You are given a 32-bit integer `num`.

Convert it into its hexadecimal representation and return the result as a string.

Hexadecimal is a **Base 16 number system**.

It uses 16 symbols:

```text
0, 1, 2, 3, 4, 5, 6, 7, 8, 9, a, b, c, d, e, f
```

The input can be positive, negative, or zero.

**Important:** For negative numbers, use the 32-bit two's complement representation.

### Examples

**Example 1:**

```cpp
Input: num = 26
Output: "1a"
```

Explanation:

```text
26 / 16 = 1 remainder 10

10 = a

Answer = 1a
```

**Example 2:**

```cpp
Input: num = -1
Output: "ffffffff"
```

**Example 3:**

```cpp
Input: num = 0
Output: "0"
```

---

# Core Concept ⭐

Before solving, understand the hexadecimal number system.

### What is Hexadecimal?

Hexadecimal is a Base 16 number system.

It uses:

- Digits `0–9` for values 0 to 9.
- Letters `a–f` for values 10 to 15.

### Decimal to Hexadecimal Mapping

| Decimal | Hexadecimal |
|---:|:---:|
| 0 | 0 |
| 1 | 1 |
| 2 | 2 |
| 3 | 3 |
| 4 | 4 |
| 5 | 5 |
| 6 | 6 |
| 7 | 7 |
| 8 | 8 |
| 9 | 9 |
| 10 | a |
| 11 | b |
| 12 | c |
| 13 | d |
| 14 | e |
| 15 | f |

For example:

```text
10 (Decimal) = a (Hexadecimal)
11 (Decimal) = b (Hexadecimal)
12 (Decimal) = c (Hexadecimal)
15 (Decimal) = f (Hexadecimal)
16 (Decimal) = 10 (Hexadecimal)
```

---

# Approach – Repeated Division by 16

### Core Idea

To convert a decimal number into hexadecimal:

1. Divide the number by 16.
2. Store the remainder.
3. Use the remainder to get the hexadecimal digit.
4. Update the number using integer division.
5. Repeat until the number becomes zero.
6. Reverse the answer.

### Why `% 16` and `/ 16`?

```cpp
int rem = n % 16;
```

Gives the remainder, which represents the next hexadecimal digit.

```cpp
n = n / 16;
```

Removes the digit that we have already extracted.

---

# Complete C++ Code (Your Solution)

```cpp
class Solution {
public:
    string toHex(int num) {

        if (num == 0) {
            return "0";
        }

        string ans = "";
        string hex = "0123456789abcdef";

        unsigned int n = num;

        while (n > 0) {

            int rem = n % 16;

            ans += hex[rem];

            n = n / 16;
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

Otherwise, the loop will not execute and the answer will remain empty.

### Step 2: Initialize Answer

```cpp
string ans = "";
```

We will store the hexadecimal digits in this string.

Initially:

```text
ans = ""
```

### Step 3: Create Hexadecimal Mapping

```cpp
string hex = "0123456789abcdef";
```

This is the most important line.

It maps decimal remainders to hexadecimal characters.

For example:

```text
hex[0]  = '0'
hex[5]  = '5'
hex[9]  = '9'
hex[10] = 'a'
hex[11] = 'b'
hex[12] = 'c'
hex[15] = 'f'
```

Instead of writing multiple `if-else` conditions, we directly access the character using its index.

### Step 4: Convert to Unsigned Integer

```cpp
unsigned int n = num;
```

**Why are we using `unsigned int`?**

This is especially important for negative numbers.

LeetCode expects negative numbers to be represented using their 32-bit two's complement representation.

For example:

```text
num = -1
```

When converted to a 32-bit unsigned integer:

```text
n = 4294967295
```

This allows us to process the number using `% 16` and `/ 16` without dealing with a negative remainder.

### Step 5: Extract Remainder

```cpp
int rem = n % 16;
```

The remainder gives us the next hexadecimal digit.

Example:

```text
26 % 16 = 10
```

Now:

```cpp
rem = 10;
```

### Step 6: Convert Remainder into Hexadecimal Character

```cpp
ans += hex[rem];
```

Since:

```cpp
hex[10] = 'a';
```

We append `'a'` to the answer.

### Step 7: Divide Number by 16

```cpp
n = n / 16;
```

We remove the digit that has already been extracted.

### Step 8: Reverse the String

```cpp
reverse(ans.begin(), ans.end());
```

Remainders are generated from right to left.

Therefore, we reverse the string to get the correct hexadecimal representation.

---

# Detailed Dry Run – Example 1

**Input:**

```cpp
num = 26;
```

### Initial Values

```cpp
string ans = "";
string hex = "0123456789abcdef";

unsigned int n = 26;
```

Initially:

```text
n = 26
ans = ""
```

### Iteration 1

Extract remainder:

```cpp
rem = n % 16;

rem = 26 % 16;
rem = 10;
```

Convert remainder into hexadecimal:

```cpp
ans += hex[10];
```

Since:

```text
hex[10] = 'a'
```

Now:

```text
ans = "a"
```

Update number:

```cpp
n = 26 / 16;
n = 1;
```

### Iteration 2

Extract remainder:

```cpp
rem = 1 % 16;
rem = 1;
```

Convert:

```cpp
ans += hex[1];
```

Now:

```text
ans = "a1"
```

Update:

```cpp
n = 1 / 16;
n = 0;
```

Loop stops because `n = 0`.

### Final Step

Reverse:

```cpp
reverse(ans.begin(), ans.end());
```

Before reverse:

```text
a1
```

After reverse:

```text
1a
```

**Final Output:**

```cpp
"1a"
```

---

# Complete Dry Run Table

Input:

```cpp
num = 26;
```

| Iteration | n | n % 16 | `hex[rem]` | ans | n / 16 |
|---|---:|---:|---|---|---:|
| 1 | 26 | 10 | a | a | 1 |
| 2 | 1 | 1 | 1 | a1 | 0 |

After reversing:

```text
"a1" → "1a"
```

Final Answer:

```text
"1a"
```

---

# Understanding Negative Numbers ⭐

This is the most important difference between LeetCode 504 (Base 7) and LeetCode 405 (Hexadecimal).

Consider:

```cpp
num = -1;
```

In a 32-bit integer, `-1` has all 32 bits set to 1.

```text
11111111 11111111 11111111 11111111
```

When interpreted as an unsigned 32-bit integer:

```text
n = 4294967295
```

Our code uses:

```cpp
unsigned int n = num;
```

Now we repeatedly divide this unsigned value by 16.

The hexadecimal representation becomes:

```text
ffffffff
```

Therefore:

```cpp
Input:  -1
Output: "ffffffff"
```

**Important:** Unlike your Base 7 solution, we do not add a minus sign for negative numbers. We use the 32-bit two's complement representation.

---

# Why Use `unsigned int`?

Compare these two declarations:

```cpp
int n = num;
```

```cpp
unsigned int n = num;
```

For positive numbers, both behave normally.

But for negative numbers, the unsigned conversion gives the corresponding value modulo \(2^{32}\) on LeetCode's 32-bit integer platform.

For example:

```text
num = -1

unsigned int n = 4294967295
```

This is why the code can generate all eight hexadecimal digits.

---


# Time and Space Complexity

Let `n` be the unsigned value being converted.

**Time Complexity: O(log₁₆ n)**

- Every iteration divides the number by 16.
- We process each hexadecimal digit once.
- Reversing the answer takes O(log₁₆ n) time.

**Space Complexity: O(log₁₆ n)**

- We store the hexadecimal digits in the `ans` string.
- The mapping string has constant size.
