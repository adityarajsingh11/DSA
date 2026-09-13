# 📝 GFG – Median in a Row-Wise Sorted Matrix

### GFG Link

[Median in a Row-Wise Sorted Matrix](https://www.geeksforgeeks.org/problems/median-in-a-row-wise-sorted-matrix1527/1)

---

# Problem Statement

Given a **row-wise sorted matrix** of size `n × m`, where both the number of rows and columns are **odd**, find the **median** of all elements.

### Example

```text
Input:
[
    [1, 3, 5],
    [2, 6, 9],
    [3, 6, 9]
]

Sorted elements:
[1, 2, 3, 3, 5, 6, 6, 9, 9]

Median = 5
```

There are `9` elements, so median is the **5th element**.

---

# Core Concept ⭐

The important idea is:

> **Don't sort the entire matrix. Use Binary Search on the Answer.**

We search for the median **value**, not its index.

For every possible value `mid`, we ask:

> **How many elements in the matrix are `<= mid`?**

#### Note : `Same concept use in Leetcode 378`

We use `upper_bound()` because every row is already sorted.

---

# Important Formula

Total elements:

```cpp
n * m
```

Median position:

```cpp
desired = (n * m + 1) / 2;
```

For example:

```text
n = 3
m = 3

desired = (3 × 3 + 1) / 2
        = 5
```

So we need the **5th smallest element**.

---

# Finding Binary Search Range

Because every row is sorted:

```text
First element of each row → minimum possible value
Last element of each row  → maximum possible value
```

So:

```cpp
low = minimum of matrix[i][0]
high = maximum of matrix[i][m-1]
```

For:

```text
1 3 5
2 6 9
3 6 9
```

```text
low = 1
high = 9
```

---

# Why `upper_bound()`? ⭐

For a sorted row:

```text
[1, 3, 5]
```

Suppose:

```text
mid = 4
```

Elements `<= 4`:

```text
1, 3
```

So count = `2`.

```cpp
upper_bound(row.begin(), row.end(), 4)
```

returns iterator to `5`.

Therefore:

```cpp
upper_bound(...) - row.begin()
```

gives:

```text
2
```

So this:

```cpp
count += upper_bound(matrix[i].begin(),
                     matrix[i].end(),
                     mid) - matrix[i].begin();
```

means:

> **Count how many elements in this row are `<= mid`.**

---

# Binary Search Logic ⭐

```cpp
if (count < desired)
    low = mid + 1;
else
    high = mid;
```

### Case 1: `count < desired`

Example:

```text
desired = 5
count = 4
```

Only 4 elements are `<= mid`.

So `mid` is **too small**.

Therefore:

```cpp
low = mid + 1;
```

Search on the **right side**.

---

### Case 2: `count >= desired`

Example:

```text
desired = 5
count = 5
```

There are already at least 5 elements `<= mid`.

So the median can be `mid` or something smaller.

Therefore:

```cpp
high = mid;
```

Search on the **left side**.

---

# Full Code

```cpp
class Solution {
public:
    int median(vector<vector<int>> &matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        int low = INT_MAX;
        int high = INT_MIN;

        // Find minimum and maximum value
        for (int i = 0; i < n; i++) {
            low = min(low, matrix[i][0]);
            high = max(high, matrix[i][m - 1]);
        }

        // Position of median
        int desired = (n * m + 1) / 2;

        // Binary search on answer
        while (low < high) {

            int mid = low + (high - low) / 2;

            int count = 0;

            // Count elements <= mid
            for (int i = 0; i < n; i++) {
                count += upper_bound(
                    matrix[i].begin(),
                    matrix[i].end(),
                    mid
                ) - matrix[i].begin();
            }

            if (count < desired) {
                low = mid + 1;
            }
            else {
                high = mid;
            }
        }

        return low;
    }
};
```

---

# Dry Run ⭐

Matrix:

```text
1 3 5
2 6 9
3 6 9
```

```text
n = 3
m = 3

desired = 5

low = 1
high = 9
```

### Iteration 1

```text
mid = 5
```

Count elements `<= 5`:

```text
[1, 3, 5] → 3
[2, 6, 9] → 1
[3, 6, 9] → 1

total = 5
```

```text
count = 5
desired = 5
```

`count >= desired`

```text
high = 5
```

---

### Iteration 2

```text
low = 1
high = 5

mid = 3
```

Count:

```text
[1, 3, 5] → 2
[2, 6, 9] → 1
[3, 6, 9] → 1

total = 4
```

```text
4 < 5
```

So:

```text
low = 4
```

---

### Iteration 3

```text
low = 4
high = 5

mid = 4
```

Count:

```text
[1, 3, 5] → 2
[2, 6, 9] → 1
[3, 6, 9] → 1

total = 4
```

Again:

```text
4 < 5
```

Therefore:

```text
low = 5
```

Now:

```text
low = 5
high = 5
```

Loop stops.

```cpp
return low;
```

### ✅ Answer = `5`

---

# Why We Don't Sort the Matrix?

A simple approach would be:

```text
Matrix → store all elements → sort → find middle
```

But that takes approximately:

```text
O(n*m log(n*m))
```

Our approach uses the fact that **each row is already sorted**.

So we use:

```text
Binary Search on value
        +
upper_bound on every row
```

---

# Complexity

Let:

```text
N = number of rows
M = number of columns
V = value range
```

For each `mid`:

```text
N rows × O(log M)
= O(N log M)
```

Binary search over values:

```text
O(log V)
```

Therefore:

```text
Time = O(N log M × log V)
```

### Space

Only variables are used:

```text
Space = O(1)
```
