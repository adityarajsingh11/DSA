# 📝 LeetCode 263 – Ugly Number

### LeetCode Link
[263. Ugly Number](https://leetcode.com/problems/ugly-number/)


---

# Problem Statement

An **ugly number** is a positive integer whose prime factors are limited to `2`, `3`, and `5`.

Return `true` if `n` is an ugly number; otherwise, return `false`.

### Example 1

```cpp
Input: n = 6
Output: true
```

**Explanation:**

Prime factors of 6:

\[
6 = 2 \times 3
\]

Only 2 and 3 are present, so 6 is an ugly number.

### Example 2

```cpp
Input: n = 1
Output: true
```

**Explanation:**

1 is considered an ugly number because it has no prime factors.

### Example 3

```cpp
Input: n = 14
Output: false
```

**Explanation:**

\[
14 = 2 \times 7
\]

7 is not allowed.

Therefore, 14 is not an ugly number.

---

# Core Concept ⭐

An ugly number can contain only these prime factors:

```text
2, 3, 5
```

Some examples:

| Number | Prime Factorization | Ugly? |
|---:|---|---|
| 1 | No prime factors | Yes |
| 2 | 2 | Yes |
| 3 | 3 | Yes |
| 5 | 5 | Yes |
| 6 | 2 × 3 | Yes |
| 10 | 2 × 5 | Yes |
| 15 | 3 × 5 | Yes |
| 30 | 2 × 3 × 5 | Yes |
| 14 | 2 × 7 | No |
| 21 | 3 × 7 | No |
| 35 | 5 × 7 | No |

**Important:** If any prime factor other than 2, 3, or 5 exists, the number is not ugly.

---

# Approach: Repeated Division 

### Core Idea

Instead of finding all prime factors separately, repeatedly divide the number by 2, 3, and 5.

If the remaining number becomes `1`, it is an ugly number.

Otherwise, it is not.

### Complete C++ Code

```cpp
class Solution {
public:
    bool isUgly(int n) {

        if (n <= 0) {
            return false;
        }

        while (n % 2 == 0) {
            n = n / 2;
        }

        while (n % 3 == 0) {
            n = n / 3;
        }

        while (n % 5 == 0) {
            n = n / 5;
        }

        return n == 1;
    }
};
```

---

# Code Explanation Step by Step

### Step 1: Handle Negative Numbers and Zero

```cpp
if (n <= 0) {
    return false;
}
```

An ugly number must be positive.

Therefore:
- Negative numbers → Not ugly.
- Zero → Not ugly.
- Positive numbers → Continue checking.

### Step 2: Divide by 2

```cpp
while (n % 2 == 0) {
    n = n / 2;
}
```

Check whether `n` is divisible by 2.

If yes, divide it by 2 repeatedly until it is no longer divisible by 2.

Example:

```text
n = 12

12 / 2 = 6
 6 / 2 = 3

Now 3 % 2 != 0

Stop.
```

Remaining number:

```text
n = 3
```

### Step 3: Divide by 3

```cpp
while (n % 3 == 0) {
    n = n / 3;
}
```

Similarly, divide by 3 repeatedly.

Example:

```text
n = 15

15 / 3 = 5

Now 5 % 3 != 0

Stop.
```

Remaining number:

```text
n = 5
```

### Step 4: Divide by 5

```cpp
while (n % 5 == 0) {
    n = n / 5;
}
```

Divide by 5 until it is no longer divisible by 5.

Example:

```text
n = 25

25 / 5 = 5
 5 / 5 = 1

Stop.
```

Remaining number:

```text
n = 1
```

### Step 5: Final Condition

```cpp
return n == 1;
```

This is the most important line.

- If `n == 1` → All prime factors were 2, 3, or 5.
- If `n != 1` → Some other prime factor exists.

---

# Dry Run

Let's take:

```cpp
n = 30;
```

Initially:

```text
n = 30
```

### Step 1: Check divisibility by 2

```cpp
while (n % 2 == 0)
```

| n | Condition | Operation | New n |
|---:|---|---|---:|
| 30 | 30 % 2 == 0 | 30 / 2 | 15 |
| 15 | 15 % 2 != 0 | Stop | 15 |

Remaining:

```text
n = 15
```

### Step 2: Check divisibility by 3

```cpp
while (n % 3 == 0)
```

| n | Condition | Operation | New n |
|---:|---|---|---:|
| 15 | 15 % 3 == 0 | 15 / 3 | 5 |
| 5 | 5 % 3 != 0 | Stop | 5 |

Remaining:

```text
n = 5
```

### Step 3: Check divisibility by 5

```cpp
while (n % 5 == 0)
```

| n | Condition | Operation | New n |
|---:|---|---|---:|
| 5 | 5 % 5 == 0 | 5 / 5 | 1 |
| 1 | 1 % 5 != 0 | Stop | 1 |

Remaining:

```text
n = 1
```

### Step 4: Final Check

```cpp
return n == 1;
```

```text
1 == 1 → true
```

**Output:**

```cpp
true
```

---

# Another Dry Run – Non-Ugly Number

Input:

```cpp
n = 14;
```

### Step 1: Divide by 2

```text
14 / 2 = 7
```

Now:

```text
n = 7
```

### Step 2: Divide by 3

```text
7 % 3 != 0
```

No division.

### Step 3: Divide by 5

```text
7 % 5 != 0
```

No division.

### Step 4: Final Check

```cpp
return n == 1;
```

```text
7 == 1 → false
```

**Output:**

```cpp
false
```

Why?

Because:

\[
14 = 2 \times 7
\]

7 is not an allowed prime factor.

---

### Time Complexity: O(log n)

Each successful division reduces `n` by a factor of 2, 3, or 5.

The total number of divisions is logarithmic in the original number.

### Space Complexity: O(1)

We use only the variable `n` and no additional data structures.
