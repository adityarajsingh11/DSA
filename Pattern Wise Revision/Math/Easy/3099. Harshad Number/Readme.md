# 📝 LeetCode 3099 – Harshad Number

### LeetCode Link
[3099. Harshad Number](https://leetcode.com/problems/harshad-number/)

### GFG Link 

*No Link found*

---

# Problem Statement

You are given a positive integer `x`.

A **Harshad Number** is a number that is divisible by the sum of its digits.

Return:
- The sum of digits if `x` is a Harshad number.
- `-1` otherwise.

### Example 1

```cpp
Input: x = 18
Output: 9
```

**Explanation:**

Sum of digits:

\[
1+8=9
\]

Check divisibility:

\[
18 \% 9 = 0
\]

Therefore, 18 is a Harshad number.

Return `9`.

### Example 2

```cpp
Input: x = 23
Output: -1
```

**Explanation:**

Sum of digits:

\[
2+3=5
\]

Check divisibility:

\[
23 \% 5 = 3
\]

Since the remainder is not zero, 23 is not a Harshad number.

Return `-1`.

---

# Core Concept ⭐

We need to perform two operations:

1. Calculate the sum of all digits.
2. Check whether the original number is divisible by that sum.

### What is a Harshad Number?

A number is called a Harshad number if:

\[
\boxed{x \% \text{sum of digits} = 0}
\]

Examples:

| Number | Sum of Digits | Divisible? | Harshad? |
|---:|---:|---|---|
| 18 | 9 | 18 % 9 = 0 | Yes |
| 21 | 3 | 21 % 3 = 0 | Yes |
| 12 | 3 | 12 % 3 = 0 | Yes |
| 23 | 5 | 23 % 5 = 3 | No |
| 19 | 10 | 19 % 10 = 9 | No |

---

# Approach 1: Using String ⭐

### Core Idea

We convert the integer into a string using `to_string()`.

Then traverse every character and convert it back into a digit.

Finally, calculate the digit sum and check divisibility.

### Complete C++ Code

```cpp
class Solution {
public:
    int sumOfTheDigitsOfHarshadNumber(int x) {

        string num = to_string(x);
        int sum = 0;

        // Calculate sum of digits
        for (int i = 0; i < num.size(); i++) {
            sum += num[i] - '0';
        }

        // Check Harshad Number
        if (x % sum == 0) {
            return sum;
        }
        else {
            return -1;
        }
    }
};
```

---

# Code Explanation Step by Step

### Step 1: Convert Integer into String

```cpp
string num = to_string(x);
```

Suppose:

```cpp
x = 18;
```

After conversion:

```text
num = "18"
```

Now we can access individual digits using their indexes.

```text
Character:  1  8
Index:      0  1
```

### Step 2: Initialize Sum

```cpp
int sum = 0;
```

We will store the sum of all digits in this variable.

Initially:

```text
sum = 0
```

### Step 3: Traverse the String

```cpp
for (int i = 0; i < num.size(); i++)
```

This loop visits every character.

For `"18"`:

- First character → `'1'`
- Second character → `'8'`

### Step 4: Convert Character into Integer

```cpp
sum += num[i] - '0';
```

**This is the most important line.**

Why do we subtract `'0'`?

Because `num[i]` is a character, not an integer.

For example:

```cpp
'1' - '0' = 1
'8' - '0' = 8
```

ASCII values are used internally:

```text
'1' = 49
'0' = 48

49 - 48 = 1
```

Therefore, subtracting `'0'` converts a numeric character into its integer value.

### Step 5: Check Divisibility

```cpp
if (x % sum == 0)
```

If the remainder is zero, the number is divisible by the sum of its digits.

Return the sum:

```cpp
return sum;
```

Otherwise:

```cpp
return -1;
```

---

# Detailed Dry Run

Let's take:

```cpp
x = 18;
```

### Initial Values

```cpp
string num = to_string(x);
int sum = 0;
```

After conversion:

```text
num = "18"

Index:  0  1
       '1' '8'

sum = 0
```

### Iteration 1: i = 0

Current character:

```cpp
num[0] = '1';
```

Calculate:

```cpp
sum += num[0] - '0';

sum = 0 + ('1' - '0');
sum = 0 + 1;

sum = 1;
```

### Iteration 2: i = 1

Current character:

```cpp
num[1] = '8';
```

Calculate:

```cpp
sum += num[1] - '0';

sum = 1 + ('8' - '0');
sum = 1 + 8;

sum = 9;
```

### Loop Stops

Now:

```text
sum = 9
```

### Final Divisibility Check

```cpp
if (x % sum == 0)
```

Substitute:

```text
18 % 9 = 0
```

Condition is true.

Therefore:

```cpp
return sum;
```

**Final Output:**

```cpp
9
```

---

# Dry Run Table

Input:

```cpp
x = 18;
```

| i | `num[i]` | `num[i] - '0'` | sum |
|---:|---|---:|---:|
| Initial | — | — | 0 |
| 0 | '1' | 1 | 1 |
| 1 | '8' | 8 | 9 |

Final check:

```text
18 % 9 == 0 → true
```

Output:

```text
9
```

---

# Another Dry Run – Not a Harshad Number

Input:

```cpp
x = 23;
```

String conversion:

```text
num = "23"
```

Initially:

```text
sum = 0
```

| i | `num[i]` | Digit | sum |
|---:|---|---:|---:|
| 0 | '2' | 2 | 2 |
| 1 | '3' | 3 | 5 |

Now:

```cpp
sum = 5;
```

Check:

```cpp
23 % 5 == 0
```

Actually:

```text
23 % 5 = 3
```

Condition is false.

Therefore:

```cpp
return -1;
```

**Output:**

```text
-1
```

---

# Approach 2: Without String (Mathematical Method)

We can calculate the sum of digits using `%` and `/`.

### Core Concept

For any integer:

```cpp
x % 10
```

Gives the last digit.

```cpp
x / 10
```

Removes the last digit.

Example:

```text
x = 123

123 % 10 = 3   → Last digit
123 / 10 = 12  → Remove last digit

12 % 10 = 2
12 / 10 = 1

1 % 10 = 1
1 / 10 = 0
```

### Complete C++ Code

```cpp
class Solution {
public:
    int sumOfTheDigitsOfHarshadNumber(int x) {

        int temp = x;
        int sum = 0;

        while (temp > 0) {

            int digit = temp % 10;

            sum += digit;

            temp = temp / 10;
        }

        if (x % sum == 0) {
            return sum;
        }

        return -1;
    }
};
```

**Important:** We use `temp` instead of `x` because we need the original `x` for the final divisibility check.

### Dry Run

Input:

```cpp
x = 18;
```

Initially:

```text
temp = 18
sum = 0
```

| Iteration | temp | `temp % 10` | sum | `temp / 10` |
|---|---:|---:|---:|---:|
| 1 | 18 | 8 | 8 | 1 |
| 2 | 1 | 1 | 9 | 0 |

Loop stops because `temp = 0`.

Final check:

```text
18 % 9 = 0
```

Output:

```text
9
```

---

# Approach Comparison

| Feature | String Method | Maths Method |
|---|---|---|
| Conversion | `to_string()` | No conversion |
| Extract digit | `num[i] - '0'` | `temp % 10` |
| Remove digit | Move to next index | `temp / 10` |
| Traversal | For loop | While loop |
| Time Complexity | O(log x) | O(log x) |
| Auxiliary Space | O(log x) | O(1) |

---

# Time and Space Complexity

Let `d` be the number of digits in `x`.

### String Approach

- **Time:** O(d) – We traverse every digit once.
- **Space:** O(d) – We create a string containing all digits.
