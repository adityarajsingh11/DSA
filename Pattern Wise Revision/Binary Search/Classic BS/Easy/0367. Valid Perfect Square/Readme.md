# 📝 LeetCode 367 – Valid Perfect Square

### LeetCode Link

[367. Valid Perfect Square](https://leetcode.com/problems/valid-perfect-square/)


### GFG Link
[Check if Given Number is Perfect Square](https://www.geeksforgeeks.org/problems/check-perfect-square5253/1)


---

# Problem Statement

Given a positive integer `num`, return `true` if `num` is a perfect square; otherwise, return `false`.

A **perfect square** is an integer that is the square of another integer.

We cannot use the built-in `sqrt()` function in the actual LeetCode problem.

### Examples

**Example 1**

```cpp
Input: num = 16
Output: true
```

Explanation:

```text
4 × 4 = 16
```

16 is a perfect square.

**Example 2**

```cpp
Input: num = 14
Output: false
```

Explanation:

```text
3 × 3 = 9
4 × 4 = 16
```

14 is not a perfect square.

**Example 3**

```cpp
Input: num = 1
Output: true
```

Explanation:

```text
1 × 1 = 1
```

---

# Core Concept ⭐

A perfect square is a number that can be represented as:

\[
num = x \times x
\]

Where `x` is an integer.

Examples:

| Number | Square | Perfect Square? |
|---:|---:|---|
| 4 | 2 × 2 | Yes |
| 9 | 3 × 3 | Yes |
| 16 | 4 × 4 | Yes |
| 25 | 5 × 5 | Yes |
| 26 | No integer square root | No |

We can solve this problem using:

1. Mathematical Approach (`sqrt()`)
2. Binary Search (without `sqrt()`)

---

# Approach 1 – Using sqrt() Function

**Note:** This approach is useful for general C++ practice, but LeetCode 367 explicitly prohibits using the built-in square root function.

### Logic

1. Calculate the square root of `num`.
2. Convert it into an integer.
3. Multiply the integer root by itself.
4. Check whether the result is equal to the original number.

### C++ Code

```cpp
class Solution {
public:
    bool isPerfectSquare(int num) {

        if(num < 0)
            return false;

        int root = sqrt(num);

        return root * root == num;
    }
};
```

### Dry Run

**Input:**

```cpp
num = 25;
```

Step 1:

```cpp
int root = sqrt(25);
root = 5;
```

Step 2:

```cpp
root * root == num
5 * 5 == 25
25 == 25
```

Output:

```cpp
true
```

### Example 2

```cpp
num = 26;
```

Step 1:

```cpp
int root = sqrt(26);
root = 5;
```

Step 2:

```cpp
5 * 5 == 26
25 == 26
```

Output:

```cpp
false
```

**Complexity:**

- Time: O(1) under fixed-width integer assumptions.
- Space: O(1).

---

# Approach 2 – Binary Search (Optimized Approach)

This is the approach required for LeetCode 367 because we cannot use `sqrt()`.

### Main Idea

We know that:

```text
1² = 1
2² = 4
3² = 9
4² = 16
5² = 25
```

As the number increases, its square also increases.

Therefore, we can apply **Binary Search** to find an integer whose square is equal to `num`.

### Why Binary Search?

Suppose:

```text
num = 16
```

We search for an integer `x` such that:

```text
x * x = 16
```

If:

- `mid * mid == num` → Perfect square found.
- `mid * mid < num` → Search in the right half.
- `mid * mid > num` → Search in the left half.

### Complete C++ Code

```cpp
class Solution {
public:
    bool isPerfectSquare(int num) {

        long long left = 0;
        long long right = num;

        while(left <= right) {

            long long mid = left + (right - left) / 2;

            long long square = mid * mid;

            if(square == num)
                return true;

            else if(square < num)
                left = mid + 1;

            else
                right = mid - 1;
        }

        return false;
    }
};
```

---

# Dry Run – Binary Search

**Input:**

```cpp
num = 16;
```

Initially:

```cpp
left = 0;
right = 16;
```

### Iteration 1

Calculate mid:

```cpp
mid = 0 + (16 - 0) / 2;
mid = 8;
```

Calculate square:

```cpp
square = 8 * 8;
square = 64;
```

Check:

```cpp
64 > 16
```

So, search in the left half.

```cpp
right = mid - 1;
right = 7;
```

### Iteration 2

```cpp
left = 0;
right = 7;

mid = 0 + (7 - 0) / 2;
mid = 3;
```

Calculate square:

```cpp
square = 3 * 3;
square = 9;
```

Check:

```cpp
9 < 16
```

So, search in the right half.

```cpp
left = mid + 1;
left = 4;
```

### Iteration 3

```cpp
left = 4;
right = 7;

mid = 4 + (7 - 4) / 2;
mid = 5;
```

Calculate square:

```cpp
square = 5 * 5;
square = 25;
```

Check:

```cpp
25 > 16
```

So:

```cpp
right = mid - 1;
right = 4;
```

### Iteration 4

```cpp
left = 4;
right = 4;

mid = 4 + (4 - 4) / 2;
mid = 4;
```

Calculate square:

```cpp
square = 4 * 4;
square = 16;
```

Check:

```cpp
16 == 16
```

Therefore:

```cpp
return true;
```

**Output:**

```cpp
true
```

---

# Dry Run Table

Input:

```cpp
num = 16;
```

| Iteration | left | right | mid | mid × mid | Condition |
|---:|---:|---:|---:|---:|---|
| 1 | 0 | 16 | 8 | 64 | right = 7 |
| 2 | 0 | 7 | 3 | 9 | left = 4 |
| 3 | 4 | 7 | 5 | 25 | right = 4 |
| 4 | 4 | 4 | 4 | 16 | Found! |

---

# Understanding Important Code Lines

### 1. Why `long long`?

```cpp
long long mid;
long long square = mid * mid;
```

Because multiplication can cause integer overflow.

For example:

```text
46341 × 46341 = 2147488281
```

This exceeds the maximum value of a signed 32-bit integer.

Using `long long` makes the multiplication safe for the given integer constraints.

### 2. Why calculate mid this way?

```cpp
long long mid = left + (right - left) / 2;
```

This is a safer way to calculate the middle index/value and avoids possible overflow from:

```cpp
(left + right) / 2
```

### 3. Why `left = mid + 1`?

```cpp
else if(square < num)
    left = mid + 1;
```

If the square is smaller than `num`, we need a bigger number.

So we search in the right half.

### 4. Why `right = mid - 1`?

```cpp
else
    right = mid - 1;
```

If the square is greater than `num`, we need a smaller number.

So we search in the left half.

### 5. Why return false outside the loop?

```cpp
return false;
```

If the binary search finishes without finding any integer whose square equals `num`, then the number is not a perfect square.

---

# Approach Comparison

| Feature | sqrt() | Binary Search |
|---|---|---|
| Technique | Mathematical | Binary Search |
| Time | O(1)* | O(log n) |
| Space | O(1) | O(1) |
| Allowed in LC 367 | No | Yes |

*O(1) assumes fixed-width integer input and standard library square-root operation.*

---

# Time and Space Complexity

For the Binary Search approach:

**Time Complexity: O(log n)**

- Every iteration eliminates half of the search space.
- Therefore, the number of iterations is logarithmic.

**Space Complexity: O(1)**

- Only a few variables are used.
- No additional array or data structure is required.

---

# Pattern Recognition 🧠

**Main Pattern:**

```text
Binary Search on Answer
        +
Mathematical Comparison
```

### Remember This Logic

```text
Find mid
   ↓
Calculate mid * mid
   ↓
Is square == num?
   ↓
Yes → return true
   ↓
No
   ↓
square < num → Search Right
square > num → Search Left
   ↓
No answer found → return false
```

### Interview Tip

Whenever a question asks you to find an integer satisfying a condition where the answer space is sorted or monotonic, think about **Binary Search on Answer**.

Related LeetCode practice:

- [69. Sqrt(x)](https://leetcode.com/problems/sqrtx/)
- [367. Valid Perfect Square](https://leetcode.com/problems/valid-perfect-square/)
- [704. Binary Search](https://leetcode.com/problems/binary-search/)

**Final takeaway:** For LeetCode 367, remember the Binary Search approach because the problem specifically asks you not to use the built-in square root function.