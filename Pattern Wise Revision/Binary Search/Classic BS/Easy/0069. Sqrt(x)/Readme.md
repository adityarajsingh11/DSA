# LeetCode 69 – Sqrt(x)

**GFG Practice Link:** [Square Root](https://www.geeksforgeeks.org/problems/square-root/1)

**LeetCode Link:** [69. Sqrt(x)](https://leetcode.com/problems/sqrtx/)

---

# Problem Statement

Given a non-negative integer `x`, return the square root of `x`, rounded down to the nearest integer.

**Important:** We need to return the integer part of the square root, not the decimal value.

### Examples

**Example 1:**
```cpp
Input: x = 8
Output: 2
```
Explanation: √8 = 2.828..., so the answer is 2.

**Example 2:**
```cpp
Input: x = 16
Output: 4
```
Explanation: √16 = 4.

**Example 3:**
```cpp
Input: x = 25
Output: 5
```

---

# Core Concept

**Binary Search on Answer**

We need to find the largest integer whose square is less than or equal to `x`.

For example, if `x = 10`:

- 3 × 3 = 9 (valid)
- 4 × 4 = 16 (greater than 10)

So the answer is 3.

# Approach – Binary Search

1. Initialize `s = 0` and `e = x`.
2. Calculate the middle element: `mid = s + (e-s)/2`.
3. Calculate `square = mid * mid`.
4. If `square == x`, return `mid`.
5. If `square < x`, store `mid` in `ans` and search on the right side.
6. If `square > x`, search on the left side.
7. When the loop ends, return `ans`.

# C++ Code

```cpp
class Solution {
public:
    long long int binarysearch(int n) {
        int s = 0;
        int e = n;

        long long int ans = -1;

        while(s <= e) {
            long long int mid = s + (e - s) / 2;
            long long int square = mid * mid;

            if(square == n) {
                return mid;
            }
            else if(square < n) {
                ans = mid;
                s = mid + 1;
            }
            else {
                e = mid - 1;
            }
        }

        return ans;
    }

    int mySqrt(int x) {
        return binarysearch(x);
    }
};
```

---

# Dry Run

**Input:** `x = 10`

| s | e | mid | mid × mid | Condition |
|---:|---:|---:|---:|---|
| 0 | 10 | 5 | 25 | 25 > 10 → e = 4 |
| 0 | 4 | 2 | 4 | 4 < 10 → ans = 2, s = 3 |
| 3 | 4 | 3 | 9 | 9 < 10 → ans = 3, s = 4 |
| 4 | 4 | 4 | 16 | 16 > 10 → e = 3 |

Now `s > e`, so the loop stops.

**Final Answer = 3**

---

# Understanding Important Lines

**1. Why use `long long`?**

```cpp
long long int square = mid * mid;
```

Because `mid * mid` can exceed the range of a normal `int`, causing integer overflow.

**2. Why initialize `ans = -1`?**

```cpp
long long int ans = -1;
```

It stores the best valid answer found so far. Whenever `mid * mid < x`, we update it.

**3. Why update `ans = mid`?**

```cpp
ans = mid;
s = mid + 1;
```

Because `mid` is a valid answer, but we want to check whether a larger valid answer exists.

**4. Why return `ans`?**

When the loop finishes, `ans` contains the largest integer whose square is less than or equal to `x`.

---

# Time and Space Complexity

- **Time Complexity:** O(log x) – Binary Search reduces the search space by half in every iteration.
- **Space Complexity:** O(1) – Only a few variables are used.
