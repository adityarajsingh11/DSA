# 📝 LeetCode 74 — Search a 2D Matrix

[74. Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/)

[Search in a Matrix — GeeksforGeeks](https://www.geeksforgeeks.org/problems/search-in-a-matrix-1587115621/1)


## Problem Statement

You are given an `m × n` matrix and an integer `target`. Return `true` if the target exists in the matrix; otherwise, return `false`.

The matrix follows two conditions:

1. Each row is sorted in non-decreasing order.
2. The first element of each row is greater than the last element of the previous row.

### Example

```text
matrix = [
    [ 1,  3,  5,  7],
    [10, 11, 16, 20],
    [23, 30, 34, 60]
]

target = 16
```

**Output: `true`**

Because `16` exists at index `{1, 2}`.

---

# Method 1: Brute Force Approach

## Core Concept

Check every element of the matrix using two nested loops.

* The outer loop traverses each row.
* The inner loop traverses each column.
* If `matrix[i][j] == target`, return `true`.
* If the target is not found after checking all elements, return `false`.

### C++ Code

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int row = matrix.size();
        int col = matrix[0].size();

        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                if (matrix[i][j] == target)
                    return true;
            }
        }

        return false;
    }
};
```

## Dry Run

Consider:

```text
matrix = [
    [ 1,  3,  5,  7],
    [10, 11, 16, 20],
    [23, 30, 34, 60]
]

target = 16
```

We check elements one by one.

| `i` | `j` | `matrix[i][j]` | Comparison with `16` |
| --: | --: | -------------: | -------------------- |
|   0 |   0 |              1 | Not equal            |
|   0 |   1 |              3 | Not equal            |
|   0 |   2 |              5 | Not equal            |
|   0 |   3 |              7 | Not equal            |
|   1 |   0 |             10 | Not equal            |
|   1 |   1 |             11 | Not equal            |
|   1 |   2 |             16 | Equal!               |

The condition becomes true:

```cpp
if (matrix[1][2] == 16)
    return true;
```

Therefore, the function returns:

```text
true
```

### Complexity Analysis

Let:

* `m` = number of rows
* `n` = number of columns

**Time Complexity:** `O(m × n)`
In the worst case, we may check every element.

**Space Complexity:** `O(1)`
We use only a few variables.

---

# Method 2: Optimized Approach Using Binary Search

## Core Concept

The matrix is sorted in a special way:

```text
[ 1,  3,  5,  7]
[10, 11, 16, 20]
[23, 30, 34, 60]
```

If we read the matrix row by row, the elements form a sorted sequence:

```text
1, 3, 5, 7, 10, 11, 16, 20, 23, 30, 34, 60
```

**Key observation:** We can treat the entire 2D matrix as a sorted 1D array without actually converting it into one.

Then we apply ordinary binary search.

### How do we convert a 1D index into a 2D index?

Suppose:

```text
m = 3 rows
n = 4 columns
```

Total elements:

```cpp
total = m * n;  // 12
```

The virtual 1D indices are:

```text
1D index:   0   1   2   3   4   5   6   7   8   9  10  11
Value:      1   3   5   7  10  11  16  20  23  30  34  60
```

We can find the corresponding matrix position using two formulas:

**Row index:**

```cpp
row_index = mid / n;
```

**Column index:**

```cpp
col_index = mid % n;
```

Here, `n` is the number of columns.

### Why do these formulas work?

Integer division tells us which row contains the element.

The remainder tells us the column position within that row.

For example, suppose:

```cpp
mid = 6;
n = 4;
```

Then:

```cpp
row_index = 6 / 4;  // 1
col_index = 6 % 4;  // 2
```

Therefore:

```cpp
matrix[row_index][col_index] = matrix[1][2];
```

And:

```text
matrix[1][2] = 16
```

---

## C++ Code

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();

        int start = 0;
        int end = n * m - 1;

        while (start <= end) {
            int mid = start + (end - start) / 2;

            int row_index = mid / m;
            int col_index = mid % m;

            if (target == matrix[row_index][col_index]) {
                return true;
            }
            else if (target > matrix[row_index][col_index]) {
                start = mid + 1;
            }
            else {
                end = mid - 1;
            }
        }

        return false;
    }
};
```

**Variable naming:**

* `n` = number of rows
* `m` = number of columns
* `start` = starting index of the virtual 1D array
* `end` = ending index of the virtual 1D array
* `mid` = middle index
* `row_index` = corresponding matrix row
* `col_index` = corresponding matrix column

---

# Dry Run — Optimized Approach

Consider:

```text
matrix = [
    [ 1,  3,  5,  7],
    [10, 11, 16, 20],
    [23, 30, 34, 60]
]

target = 16
```

### Step 1: Initialize variables

```cpp
int n = matrix.size();     // 3
int m = matrix[0].size();  // 4
```

Total elements:

```text
n × m = 3 × 4 = 12
```

Therefore:

```cpp
start = 0;
end = n * m - 1;
```

So:

```text
start = 0
end = 11
```

Our virtual 1D array is:

```text
Index:  0  1  2  3  4   5   6   7   8   9  10  11
Value:  1  3  5  7  10  11  16  20  23  30  34  60
```

## Iteration 1

### Calculate the middle index

```cpp
mid = start + (end - start) / 2;
```

Substitute:

```text
mid = 0 + (11 - 0) / 2
    = 5
```

So:

```text
mid = 5
```

### Convert 1D index to 2D index

```cpp
row_index = mid / m;
col_index = mid % m;
```

Substitute:

```text
row_index = 5 / 4 = 1
col_index = 5 % 4 = 1
```

Therefore:

```cpp
matrix[row_index][col_index] = matrix[1][1];
```

The element is:

```text
matrix[1][1] = 11
```

Visual representation:

```text
[ 1,  3,  5,  7]
[10, [11], 16, 20]
[23, 30, 34, 60]
```

### Compare with the target

```text
target = 16
current = 11
```

Check:

```cpp
if (target == current)
```

```text
16 == 11 → false
```

Next:

```cpp
else if (target > current)
```

```text
16 > 11 → true
```

Therefore:

```cpp
start = mid + 1;
```

```text
start = 5 + 1 = 6
```

Updated boundaries:

```text
start = 6
end = 11
```

Since the target is greater than `11`, we eliminate the indices from `0` to `5`.


## Iteration 2

Current values:

```text
start = 6
end = 11
```

### Calculate the middle index

```text
mid = start + (end - start) / 2
    = 6 + (11 - 6) / 2
    = 6 + 2
    = 8
```

So:

```text
mid = 8
```

### Convert 1D index to 2D index

```cpp
row_index = mid / m;
col_index = mid % m;
```

Substitute:

```text
row_index = 8 / 4 = 2
col_index = 8 % 4 = 0
```

Therefore:

```cpp
matrix[2][0] = 23;
```

Visual representation:

```text
[ 1,  3,  5,  7]
[10, 11, 16, 20]
[[23], 30, 34, 60]
```

### Compare with the target

```text
target = 16
current = 23
```

Check:

```cpp
if (target == current)
```

```text
16 == 23 → false
```

Next:

```cpp
else if (target > current)
```

```text
16 > 23 → false
```

Therefore, the final `else` executes:

```cpp
end = mid - 1;
```

```text
end = 8 - 1 = 7
```

Updated boundaries:

```text
start = 6
end = 7
```

Since `16 < 23`, we eliminate indices from `8` to `11`.


## Iteration 3

Current values:

```text
start = 6
end = 7
```

### Calculate the middle index

```text
mid = 6 + (7 - 6) / 2
    = 6
```

So:

```text
mid = 6
```

### Convert 1D index to 2D index

```text
row_index = 6 / 4 = 1
col_index = 6 % 4 = 2
```

Therefore:

```cpp
matrix[1][2] = 16;
```

Visual representation:

```text
[ 1,  3,  5,  7]
[10, 11, [16], 20]
[23, 30, 34, 60]
```

### Compare with the target

```text
target = 16
current = 16
```

Check:

```cpp
if (target == matrix[row_index][col_index])
```

```text
16 == 16 → true
```

The code executes:

```cpp
return true;
```

**Final output: `true`**

---

# What Happens If the Target Is Not Present?

Consider the same matrix, but:

```text
target = 13
```

The algorithm will keep adjusting `start` and `end` based on the comparisons.

If the target is not found, eventually:

```text
start > end
```

The `while` loop terminates, and the function returns:

```cpp
return false;
```

---

# Complexity Analysis

Let:

* `n` = number of rows
* `m` = number of columns

| Approach      | Time Complexity | Auxiliary Space |
| ------------- | --------------- | --------------- |
| Brute Force   | `O(n × m)`      | `O(1)`          |
| Binary Search | `O(log(n × m))` | `O(1)`          |

Since:

```text
log(n × m) = log n + log m
```

The optimized time complexity can also be written as:

```text
O(log n + log m)
```

We do not create a separate 1D array, so the auxiliary space remains `O(1)`.


---
---
---


**LeetCode 74 mein columns automatically sorted hote hain.** Chalo mathematically samajhte hain.

### Given Conditions

1. Har row sorted hai.
2. Har row ka first element, previous row ke last element se bada hai.

Example:

```cpp
[
    [ 1,  3,  5,  7],
    [10, 11, 16, 20],
    [23, 30, 34, 60]
]
```

### Columns automatically sorted kyun hain?

Suppose hum kisi bhi column `j` ko consider karte hain.

Humein pata hai:

```text
Previous row ka last element < Next row ka first element
```

Mathematically:

```text
matrix[i][n-1] < matrix[i+1][0]
```

Aur kyunki har row sorted hai:

```text
matrix[i][j] <= matrix[i][n-1]
```

Similarly, next row sorted hai:

```text
matrix[i+1][0] <= matrix[i+1][j]
```

In teeno ko combine karne par:

```text
matrix[i][j]
    <= matrix[i][n-1]
    < matrix[i+1][0]
    <= matrix[i+1][j]
```

Therefore:

```text
matrix[i][j] < matrix[i+1][j]
```

**Hence, har column bhi strictly increasing hoga!** ✅

### Toh kya Staircase Search LeetCode 74 mein work karega?

**Haan!** Staircase Search LeetCode 74 mein bhi work karega, kyunki uski conditions rows aur columns dono ko sorted guarantee karti hain.

Lekin complexity compare karo:

| Approach                          | Time Complexity |
| --------------------------------- | --------------- |
| Binary Search on flattened matrix | `O(log(m × n))` |
| Staircase Search                  | `O(m + n)`      |

Yahan `m` = rows aur `n` = columns.

### Interview mein kya use karna chahiye?

* **LeetCode 74:** Flattened Binary Search — `O(log(m × n))`, jo faster hai.
* **LeetCode 240:** Staircase Search — `O(m + n)`, kyunki matrix ko flattened sorted array nahi maan sakte.

**Yaad rakhna:** LeetCode 74 mein staircase search invalid nahi hai. Bas flattened binary search zyada efficient hai. 💯
