# 📝 LeetCode 4126 – Count Valid K-Distance Strings

### LeetCode Link
[4126. Count Valid K-Distance Strings](https://leetcode.com/problems/count-valid-k-distance-strings/)

### GFG Link
There is no exact GFG equivalent of this problem.

---

# Problem Statement

You are given two integers `n` and `k`.

A string `s` of length `n`, consisting of lowercase English letters, is called **valid** if:

```cpp
s[i] != s[i + k]
```

for every index:

```cpp
0 <= i < n - k
```

Return the total number of valid strings of length `n`, modulo `10^9 + 7`.

In simple words, characters that are exactly `k` positions apart must be different.

---

# Understanding the Question with Examples

### Example 1

**Input:**
```cpp
n = 4, k = 2;
```

We need to create a string of length 4.

The condition is:

```cpp
s[0] != s[2]
s[1] != s[3]
```

Let's understand the positions:

```text
Index:    0    1    2    3
String:   a    b    ?    ?
```

- Position 0 can contain any of the 26 letters.
- Position 1 can contain any of the 26 letters.
- Position 2 cannot be equal to position 0, so it has 25 choices.
- Position 3 cannot be equal to position 1, so it has 25 choices.

Therefore:

```text
Total = 26 × 26 × 25 × 25
      = 676 × 625
      = 422500
```

**Output:**
```cpp
422500
```

### Example 2

**Input:**
```cpp
n = 3, k = 3;
```

Here, `n == k`.

There is no valid index satisfying `0 <= i < n-k`, because:

```text
0 <= i < 0
```

No restrictions exist.

Therefore, all three positions can contain any of the 26 letters.

```text
Answer = 26 × 26 × 26
       = 26³
       = 17576
```

**Output:**
```cpp
17576
```

---

# Core Concept ⭐

**Mathematics + Counting + Binary Exponentiation**

The most important observation is:

- First `k` positions have 26 choices each.
- Every remaining position has 25 choices.

### Why?

Consider:

```text
n = 5, k = 2
```

The string positions are:

```text
Index:  0   1   2   3   4
```

Conditions:

```text
s[0] != s[2]
s[1] != s[3]
s[2] != s[4]
```

Let's understand the choices:

| Position | Condition | Choices |
|---|---|---:|
| 0 | No restriction | 26 |
| 1 | No restriction | 26 |
| 2 | Different from position 0 | 25 |
| 3 | Different from position 1 | 25 |
| 4 | Different from position 2 | 25 |

Therefore:

```text
Answer = 26 × 26 × 25 × 25 × 25
```

```text
Answer = 26² × 25³
```

### Mathematical Formula

There are two cases.

**Case 1: When `n <= k`**

There are no restrictions because no two positions are exactly `k` distance apart.

```text
Answer = 26^n
```

**Case 2: When `n > k`**

First `k` positions have 26 choices, and the remaining `n-k` positions have 25 choices.

```text
Answer = 26^k × 25^(n-k)
```

We can combine both cases using:

```cpp
long long ans = power(26, min(n, k));
```

And if `n > k`:

```cpp
ans = (ans * power(25, n - k)) % mod;
```

---

# Important Concept: Why Binary Exponentiation?

We need to calculate large powers such as:

```text
26^100000
25^50000
```

Using the library function:

```cpp
pow(26, n);
```

can cause overflow and precision errors.

For example, `long long` can store values only up to approximately:

```text
9.22 × 10^18
```

But large powers can exceed this limit.

Therefore, we use **Binary Exponentiation with Modulo**.

### Binary Exponentiation Code

```cpp
long long power(long long a, long long b) {
    long long ans = 1;

    while (b > 0) {

        if (b % 2 == 1) {
            ans = (ans * a) % mod;
        }

        a = (a * a) % mod;
        b = b / 2;
    }

    return ans;
}
```

### Understanding the Logic

We use two important operations:

**1. If power is odd:**

```cpp
if (b % 2 == 1) {
    ans = (ans * a) % mod;
}
```

Multiply the current base with the answer.

**2. Square the base and divide the power by 2:**

```cpp
a = (a * a) % mod;
b = b / 2;
```

This reduces the number of iterations significantly.

For example:

```text
2^5 = 32
```

Binary exponentiation calculates it in only 3 iterations.

---

# C++ Solution

```cpp
class Solution {
public:
    long long mod = 1000000007;

    // Binary Exponentiation
    long long power(long long a, long long b) {
        long long ans = 1;

        while (b > 0) {

            if (b % 2 == 1) {
                ans = (ans * a) % mod;
            }

            a = (a * a) % mod;
            b = b / 2;
        }

        return ans;
    }

    int countValidStrings(int n, int k) {

        long long ans = power(26, min(n, k));

        if (n > k) {
            ans = (ans * power(25, n - k)) % mod;
        }

        return ans;
    }
};
```

---

# Code Explanation

### 1. Initialize Modulo

```cpp
long long mod = 1000000007;
```

The question asks us to return the answer modulo:

```text
10^9 + 7 = 1000000007
```

Modulo helps keep the intermediate results within a manageable range.

### 2. Create Power Function

```cpp
long long power(long long a, long long b)
```

This function calculates:

```text
a^b % mod
```

using Binary Exponentiation.

For example:

```cpp
power(2, 5);
```

Returns:

```text
32
```

### 3. Calculate the First Part

```cpp
long long ans = power(26, min(n, k));
```

The first `k` positions can contain any of the 26 letters.

If `n < k`, all `n` positions have 26 choices.

That's why we use:

```cpp
min(n, k)
```

### 4. Calculate the Remaining Positions

```cpp
if (n > k) {
    ans = (ans * power(25, n - k)) % mod;
}
```

Every remaining position has 25 choices because it must be different from the character exactly `k` positions before it.

We multiply both results and apply modulo.

---

# Detailed Dry Run

Consider:

```cpp
n = 4, k = 2;
```

Our formula:

```text
Answer = 26² × 25²
```

### Step 1: Calculate First Part

```cpp
long long ans = power(26, min(4, 2));
```

Therefore:

```text
ans = power(26, 2)
ans = 676
```

### Step 2: Check Condition

```cpp
if (n > k)
```

```text
4 > 2 → TRUE
```

So we calculate the remaining choices.

### Step 3: Calculate Second Part

```cpp
power(25, n - k)
```

```text
power(25, 2)
= 625
```

Now:

```cpp
ans = (676 * 625) % mod;
```

```text
ans = 422500
```

### Final Output

```cpp
422500
```

---

# Detailed Dry Run of Binary Exponentiation

Let's understand the `power()` function separately.

Consider:

```cpp
power(2, 5);
```

Initially:

```text
a = 2
b = 5
ans = 1
```

| Iteration | a | b | b % 2 | ans after condition |
|---|---:|---:|---:|---:|
| 1 | 2 | 5 | 1 | 2 |
| 2 | 4 | 2 | 0 | 2 |
| 3 | 16 | 1 | 1 | 32 |

After each iteration:

```cpp
a = (a * a) % mod;
b = b / 2;
```

At the end:

```text
b = 0
```

The loop stops and returns:

```text
32
```

---

# Time and Space Complexity

Let `n` be the length of the string.

### Time Complexity

We calculate at most two powers using Binary Exponentiation.

- First power: `O(log(min(n,k)))`
- Second power: `O(log(n-k))`

**Overall Time Complexity: `O(log n)`**

### Space Complexity

We use only a few variables:

- `ans`
- `a`
- `b`
- `mod`

**Space Complexity: `O(1)`**

---

# Pattern Recognition ⭐

| Concept | Purpose |
|---|---|
| Mathematical Counting | Count valid strings without generating them |
| Combinatorics | Calculate the number of choices for each position |
| Modulo | Prevent intermediate results from growing too large |
| Binary Exponentiation | Calculate large powers efficiently |
