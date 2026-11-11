# 📝 LeetCode 507 – Perfect Number

### LeetCode Link
[507. Perfect Number](https://leetcode.com/problems/perfect-number/)


---

# Problem Statement

A **perfect number** is a positive integer that is equal to the sum of all its positive divisors, excluding the number itself.

Return `true` if `num` is a perfect number; otherwise, return `false`.

### Example 1

```cpp
Input: num = 28
Output: true
```

**Explanation:**

Divisors of 28, excluding 28 itself:

```text
1, 2, 4, 7, 14
```

Their sum:

\[
1+2+4+7+14=28
\]

Since the sum equals the original number, 28 is a perfect number.

### Example 2

```cpp
Input: num = 7
Output: false
```

Divisors:

```text
1
```

Sum = 1

Since `1 != 7`, it is not a perfect number.

---

# Core Concept ⭐

Before solving, understand two things.

### What is a divisor?

A number `i` is a divisor of `num` if it divides `num` completely.

```cpp
num % i == 0
```

Example:

```text
28 % 4 = 0
```

Therefore, 4 is a divisor of 28.

### What is a Perfect Number?

If the sum of all divisors, excluding the number itself, equals the original number, it is called a perfect number.

```text
num = 28

Divisors = 1, 2, 4, 7, 14

Sum = 1 + 2 + 4 + 7 + 14
    = 28

Perfect Number = true
```

---

# Approach 1: Brute Force

### Logic

We check every number from `1` to `num - 1`.

If a number divides `num` completely, add it to `sum`.

Finally, compare `sum` with `num`.

### Complete C++ Code

```cpp
class Solution {
public:
    bool checkPerfectNumber(int num) {

        int sum = 0;

        for (int i = 1; i < num; i++) {

            if (num % i == 0) {
                sum += i;
            }
        }

        return sum == num;
    }
};
```

### Dry Run

**Input:**

```cpp
num = 28;
```

Initially:

```cpp
sum = 0;
```

Loop:

```cpp
for (int i = 1; i < 28; i++)
```

We check every number from 1 to 27.

| i | `28 % i == 0` | Divisor? | sum |
|---:|---|---|---:|
| 1 | Yes | Yes | 1 |
| 2 | Yes | Yes | 3 |
| 3 | No | No | 3 |
| 4 | Yes | Yes | 7 |
| 5 | No | No | 7 |
| 6 | No | No | 7 |
| 7 | Yes | Yes | 14 |
| 8 | No | No | 14 |
| 9 | No | No | 14 |
| 10 | No | No | 14 |
| 11 | No | No | 14 |
| 12 | No | No | 14 |
| 13 | No | No | 14 |
| 14 | Yes | Yes | 28 |
| 15–27 | No | No | 28 |

Finally:

```cpp
return sum == num;

return 28 == 28;  // true
```

**Output:**

```cpp
true
```

### Complexity Analysis

- **Time Complexity:** O(n) – We check every number from 1 to n-1.
- **Space Complexity:** O(1) – Only a few variables are used.

### Limitation

Suppose:

```cpp
num = 1000000000;
```

We may need to perform almost one billion iterations.

We can optimize this using the concept of **Divisor Pairs**.

---

# Approach 2: Optimized – Square Root Method ⭐

This is the most important approach.

### Core Concept: Divisors Come in Pairs

Whenever a number `i` divides `num`, another divisor automatically exists:

\[
\text{Other divisor} = \frac{num}{i}
\]

For example:

```text
num = 28
```

Divisor pairs:

```text
1 × 28 = 28
2 × 14 = 28
4 × 7  = 28
```

Notice:

| First Divisor (i) | Second Divisor (num/i) |
|---:|---:|
| 1 | 28 |
| 2 | 14 |
| 4 | 7 |

We don't need to check every number up to 28.

We only need to check numbers up to:

\[
\sqrt{num}
\]

Because after the square root, divisor pairs start repeating in reverse order.

### Visual Understanding

```text
num = 28

1 × 28
2 × 14
4 × 7
     ↑
  √28 ≈ 5.29
```

We only check:

```text
i = 1, 2, 3, 4, 5
```

Whenever we find a divisor, we add both members of its pair.

**Important:** We exclude `num` itself from the sum.

---

# Optimized C++ Code

```cpp
class Solution {
public:
    bool checkPerfectNumber(int num) {

        if (num <= 1) return false;

        int sum = 1;

        for (int i = 2; i <= num / i; i++) {

            if (num % i == 0) {

                sum += i;

                if (i != num / i) {
                    sum += num / i;
                }
            }
        }

        return sum == num;
    }
};
```

---

# Code Explanation Step by Step

### Step 1: Handle numbers less than or equal to 1

```cpp
if (num <= 1) return false;
```

Why?

- 1 has no proper positive divisors.
- A perfect number must be greater than 1.

Therefore, we directly return `false`.

### Step 2: Initialize sum with 1

```cpp
int sum = 1;
```

Why start with 1?

Every number greater than 1 has `1` as a proper divisor.

For example:

```text
28 → 1, 2, 4, 7, 14
```

We already know that 1 is a divisor, so we add it initially.

**Important:** We start the loop from `i = 2` to avoid adding 1 twice.

### Step 3: Run loop until square root

```cpp
for (int i = 2; i <= num / i; i++)
```

This checks possible divisors only up to the square root of `num`.

For example:

```text
num = 28

√28 ≈ 5.29

i = 2, 3, 4, 5
```

**Why use `i <= num / i` instead of `i * i <= num`?**

Both conditions are mathematically equivalent for positive integers.

However:

```cpp
i <= num / i
```

avoids potential integer overflow from `i * i`.

### Step 4: Check whether i is a divisor

```cpp
if (num % i == 0)
```

If the remainder is zero, `i` divides `num` completely.

For example:

```text
28 % 2 = 0
```

So 2 is a divisor.

### Step 5: Add the first divisor

```cpp
sum += i;
```

If `i = 2`:

```text
sum = 1 + 2 = 3
```

### Step 6: Add the second divisor

```cpp
if (i != num / i) {
    sum += num / i;
}
```

This is the most important part of the optimized solution.

Suppose:

```text
num = 28
i = 2
```

Then:

```text
num / i = 28 / 2 = 14
```

We add both divisors:

```text
sum = sum + 2 + 14
```

But why do we check:

```cpp
i != num / i
```

Let's understand that.

Consider:

```text
num = 36

6 × 6 = 36
```

When `i = 6`:

```text
i = 6
num / i = 6
```

Both divisors are the same.

If we add both, 6 will be counted twice.

Therefore, we add the second divisor only when it is different from the first.

### Step 7: Final comparison

```cpp
return sum == num;
```

If the sum of proper divisors equals the original number, return `true`; otherwise, return `false`.

---

# Detailed Dry Run – Optimized Approach

Let's dry run the optimized solution with:

```cpp
num = 28;
```

### Initial Values

```cpp
if (num <= 1) return false;
```

Condition:

```text
28 <= 1 → false
```

Continue.

```cpp
int sum = 1;
```

Initially:

```text
sum = 1
```

Loop:

```cpp
for (int i = 2; i <= num / i; i++)
```

Since:

\[
\sqrt{28}\approx5.29
\]

The loop runs for `i = 2, 3, 4, 5`.

### Iteration 1: i = 2

Loop condition:

```text
2 <= 28/2
2 <= 14 → true
```

Check divisor:

```cpp
28 % 2 == 0
```

True!

Now:

```cpp
sum += i;
sum = 1 + 2 = 3;
```

Find the paired divisor:

```cpp
num / i = 28 / 2 = 14;
```

Check:

```cpp
if (2 != 14)
```

True.

Add 14:

```cpp
sum = 3 + 14 = 17;
```

Current divisors added:

```text
1, 2, 14

sum = 17
```

### Iteration 2: i = 3

Loop condition:

```text
3 <= 28/3
3 <= 9 → true
```

Check:

```cpp
28 % 3 == 0
```

False.

So we don't add anything.

```text
sum = 17
```

### Iteration 3: i = 4

Loop condition:

```text
4 <= 28/4
4 <= 7 → true
```

Check:

```cpp
28 % 4 == 0
```

True!

Add first divisor:

```cpp
sum = 17 + 4 = 21;
```

Find paired divisor:

```cpp
num / i = 28 / 4 = 7;
```

Check:

```cpp
if (4 != 7)
```

True.

Add 7:

```cpp
sum = 21 + 7 = 28;
```

Current divisors added:

```text
1, 2, 14, 4, 7

sum = 28
```

### Iteration 4: i = 5

Loop condition:

```text
5 <= 28/5
5 <= 5 → true
```

Check:

```cpp
28 % 5 == 0
```

False.

No change:

```text
sum = 28
```

### Iteration 5: i = 6

Loop condition:

```text
6 <= 28/6
6 <= 4 → false
```

Loop stops.

### Final Comparison

```cpp
return sum == num;
```

Substitute:

```text
28 == 28 → true
```

**Final Output:**

```cpp
true
```

---

# Complete Dry Run Table

For quick revision:

| i | `num / i` | `num % i == 0` | Divisors added | sum |
|---:|---:|---|---|---:|
| Initial | — | — | 1 | 1 |
| 2 | 14 | Yes | 2, 14 | 17 |
| 3 | 9 | No | — | 17 |
| 4 | 7 | Yes | 4, 7 | 28 |
| 5 | 5 | No | — | 28 |
| 6 | 4 | Loop stops | — | 28 |

Final:

```text
sum = 28
num = 28

sum == num → true
```

---

# Special Case: Perfect Square

Consider:

```cpp
num = 36;
```

Divisor pairs:

```text
1 × 36
2 × 18
3 × 12
4 × 9
6 × 6
```

Notice the last pair:

```text
6 × 6
```

Here both divisors are identical.

Our condition:

```cpp
if (i != num / i)
```

prevents adding 6 twice.

Dry run:

| i | `36 % i == 0` | Divisors added | sum |
|---:|---|---|---:|
| Initial | — | 1 | 1 |
| 2 | Yes | 2, 18 | 21 |
| 3 | Yes | 3, 12 | 36 |
| 4 | No | — | 36 |
| 5 | No | — | 36 |
| 6 | Yes | 6 only | 42 |

Final:

```text
sum = 42
```

Since:

```text
42 != 36
```

Output:

```cpp
false
```

---

# Approach Comparison

| Feature | Brute Force | Optimized |
|---|---|---|
| Loop starts | 1 | 2 |
| Loop ends | `num - 1` | `num / i` |
| Divisor handling | Add `i` | Add `i` and `num/i` |
| Initial sum | 0 | 1 |
| Time Complexity | O(n) | O(√n) |
| Space Complexity | O(1) | O(1) |

---

# Time and Space Complexity

### Brute Force

**Time Complexity: O(n)**

We check every number from 1 to `num - 1`.

**Space Complexity: O(1)**

Only `sum` and `i` are used.

### Optimized

**Time Complexity: O(√n)**

We check divisors only up to the square root of `num`.

**Space Complexity: O(1)**

Only a few variables are used.
