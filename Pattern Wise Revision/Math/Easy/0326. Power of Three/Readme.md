# 📝 LeetCode 326 – Power of Three

### LeetCode Link
[326. Power of Three](https://leetcode.com/problems/power-of-three/)


---

# Problem Statement

Given an integer `n`, return `true` if it is a power of three. Otherwise, return `false`.

An integer `n` is a power of three if there exists an integer `x` such that:

\[
n = 3^x
\]

### Examples

**Example 1:**

```cpp
Input: n = 27
Output: true
```

Explanation:

\[
27 = 3 \times 3 \times 3 = 3^3
\]

**Example 2:**

```cpp
Input: n = 9
Output: true
```

Explanation:

\[
9 = 3 \times 3 = 3^2
\]

**Example 3:**

```cpp
Input: n = 45
Output: false
```

Explanation:

45 cannot be represented as an exact power of 3.

---

# Core Concept ⭐

First, understand what a power of three means.

A number is a power of three if we can obtain it by multiplying 3 repeatedly.

```text
3^0 = 1
3^1 = 3
3^2 = 9
3^3 = 27
3^4 = 81
3^5 = 243
```

Some examples:

| Number | Power of 3? |
|---:|---|
| 1 | Yes (3⁰) |
| 3 | Yes (3¹) |
| 9 | Yes (3²) |
| 27 | Yes (3³) |
| 45 | No |
| 81 | Yes (3⁴) |
| 100 | No |

**Important:** `1` is also a power of three because \(3^0=1\).

---

# Approach: Repeated Division

### Core Idea

Keep dividing `n` by 3 as long as it is completely divisible by 3.

After repeated division:

- If `n == 1`, it is a power of three.
- If `n != 1`, it is not a power of three.

### Complete C++ Code

Your solution:

```cpp
class Solution {
public:
    bool isPowerOfThree(int n) {

        if (n <= 0) {
            return false;
        }

        while (n % 3 == 0) {
            n = n / 3;
        }

        if (n == 1) {
            return true;
        }
        else {
            return false;
        }
    }
};
```

---

# Code Explanation Step by Step

### Step 1: Handle Zero and Negative Numbers

```cpp
if (n <= 0) {
    return false;
}
```

A power of three must be positive.

Therefore:

- `n = 0` → false
- `n = -3` → false
- `n = 9` → Continue checking

### Step 2: Repeatedly Divide by 3

```cpp
while (n % 3 == 0) {
    n = n / 3;
}
```

This is the most important part.

We check whether `n` is divisible by 3.

If yes, divide it by 3.

The process continues until `n` is no longer divisible by 3.

**Example:**

```text
n = 81

81 / 3 = 27
27 / 3 = 9
 9 / 3 = 3
 3 / 3 = 1
```

Now:

```text
n = 1
```

### Step 3: Final Condition

```cpp
if (n == 1) {
    return true;
}
else {
    return false;
}
```

Why check `n == 1`?

Because a power of three contains only factors of 3.

After removing all factors of 3:

- Remaining `1` → Power of three.
- Any other number → Not a power of three.

---

# Dry Run

Let's take:

```cpp
n = 81;
```

### Initial Values

```text
n = 81
```

### Iteration 1

Check:

```cpp
81 % 3 == 0
```

True!

Divide:

```cpp
n = 81 / 3;
n = 27;
```

### Iteration 2

Check:

```cpp
27 % 3 == 0
```

True!

Divide:

```cpp
n = 27 / 3;
n = 9;
```

### Iteration 3

Check:

```cpp
9 % 3 == 0
```

True!

Divide:

```cpp
n = 9 / 3;
n = 3;
```

### Iteration 4

Check:

```cpp
3 % 3 == 0
```

True!

Divide:

```cpp
n = 3 / 3;
n = 1;
```

### Iteration 5

Check:

```cpp
1 % 3 == 0
```

False!

Loop stops.

### Final Condition

```cpp
n == 1
```

```text
1 == 1 → true
```

**Output:**

```cpp
true
```

---

# Dry Run Table

Input:

```cpp
n = 81;
```

| Iteration | Current n | `n % 3 == 0` | Operation | New n |
|---|---:|---|---|---:|
| 1 | 81 | True | 81 / 3 | 27 |
| 2 | 27 | True | 27 / 3 | 9 |
| 3 | 9 | True | 9 / 3 | 3 |
| 4 | 3 | True | 3 / 3 | 1 |
| 5 | 1 | False | Stop | 1 |

Final:

```cpp
return n == 1;  // true
```

---

# Another Dry Run – Not a Power of Three

Input:

```cpp
n = 45;
```

Initially:

```text
n = 45
```

### Iteration 1

```cpp
45 % 3 == 0  // true
n = 45 / 3 = 15;
```

### Iteration 2

```cpp
15 % 3 == 0  // true
n = 15 / 3 = 5;
```

### Iteration 3

```cpp
5 % 3 == 0  // false
```

Loop stops.

Now:

```text
n = 5
```

Final condition:

```cpp
5 == 1  // false
```

**Output:**

```cpp
false
```

Why?

Because:

\[
45 = 3 \times 3 \times 5
\]

The remaining factor `5` is not allowed.

---

# Why Do We Use While Instead of If?

Consider:

```cpp
n = 81;
```

If we use `if`:

```cpp
if (n % 3 == 0) {
    n = n / 3;
}
```

Only one division happens:

```text
81 / 3 = 27
```

But 27 is still divisible by 3.

We need to divide repeatedly until no more factors of 3 remain.

Therefore, we use:

```cpp
while (n % 3 == 0) {
    n = n / 3;
}
```

**Remember:**

- `if` → Checks and executes once.
- `while` → Repeats as long as the condition is true.

---

# Time and Space Complexity

Let `n` be the input number.

**Time Complexity: O(log₃ n)**

Every iteration divides `n` by 3.

For example, 81 requires only four successful divisions.

**Space Complexity: O(1)**

We use only the variable `n`.

