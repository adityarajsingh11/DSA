# 📝 LeetCode 74 — Search a 2D Matrix

### LeetCode Link

[74. Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/)

### GFG Link

[Search in a sorted matrix](https://www.geeksforgeeks.org/problems/search-in-a-matrix-1587115621/1)

---

# Problem Statement

Given a matrix where:

1. Every row is sorted in **increasing order**.
2. The **first element of each row** is greater than the **last element of the previous row**.

Find whether `target` exists in the matrix.

Return `true` if found, otherwise `false`.

### Example

```text
matrix =
1   3   5   7
10  11  16  20
23  30  34  60

target = 16
```

Output:

```text
true
```

Because `16` exists in the matrix.

---

# Core Concept ⭐

This matrix is actually like a **sorted 1D array**:

```text
1  3  5  7  10  11  16  20  23  30  34  60
```

So we can apply **Binary Search**.

There are **2 approaches**.

---

# Method 1 — Row Selection + Binary Search

### Idea

First find which row can contain the target.

For every row:

```cpp
if(matrix[i][0] <= target &&
   target <= matrix[i][m-1])
```

Then apply Binary Search on that row.

### Code

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {

        int n = matrix.size();
        int m = matrix[0].size();

        for(int i = 0; i < n; i++) {

            // Check if target can be in this row
            if(matrix[i][0] <= target &&
               target <= matrix[i][m-1]) {

                int start = 0;
                int end = m - 1;

                while(start <= end) {

                    int mid = start + (end - start) / 2;

                    if(matrix[i][mid] == target)
                        return true;

                    else if(target > matrix[i][mid])
                        start = mid + 1;

                    else
                        end = mid - 1;
                }
            }
        }

        return false;
    }
};
```

### Complexity

```text
Finding row     → O(n)
Binary Search   → O(log m)

Total           → O(n × log m)
Space           → O(1)
```

### Important

We don't perform binary search on every row.

We first check:

```cpp
matrix[i][0] <= target <= matrix[i][m-1]
```

So only the possible row gets searched.

---

# Method 2 ⭐ — Treat Matrix as 1D

This is the **better approach**.

### Main Idea

For:

```text
3 × 4 matrix
```

we have:

```text
3 * 4 = 12 elements
```

So imagine:

```text
Index:
0  1  2  3  4   5   6   7   8   9   10  11

1  3  5  7  10  11  16  20  23  30  34  60
```

Apply normal Binary Search from:

```cpp
start = 0
end = n*m - 1
```

### But how convert 1D index to 2D?

This is the most important part:

```cpp
row = mid / m;
col = mid % m;
```

So:

```text
1D index → 2D position

row = index / number_of_columns
col = index % number_of_columns
```

Example:

```text
m = 4
mid = 6

row = 6 / 4 = 1
col = 6 % 4 = 2
```

Therefore:

```cpp
matrix[1][2]
```

which is:

```text
1   3   5   7
10  11  16  20
         ↑
```

---

# Full Code — Method 2 ⭐

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {

        int n = matrix.size();
        int m = matrix[0].size();

        int start = 0;
        int end = n * m - 1;

        while(start <= end) {

            int mid = start + (end - start) / 2;

            // Convert 1D index to 2D index
            int row = mid / m;
            int col = mid % m;

            if(matrix[row][col] == target)
                return true;

            else if(target > matrix[row][col])
                start = mid + 1;

            else
                end = mid - 1;
        }

        return false;
    }
};
```

---

# Dry Run — Method 2

```text
matrix =
1   3   5   7
10  11  16  20
23  30  34  60

target = 16
```

Total elements:

```text
n = 3
m = 4

n*m = 12
```

Initial:

```text
start = 0
end = 11
```

### Step 1

```text
mid = 0 + (11-0)/2
    = 5
```

Convert:

```text
row = 5/4 = 1
col = 5%4 = 1
```

So:

```text
matrix[1][1] = 11
```

`16 > 11`

Therefore:

```text
start = 6
```

---

### Step 2

```text
start = 6
end = 11

mid = 8
```

```text
row = 8/4 = 2
col = 8%4 = 0
```

```text
matrix[2][0] = 23
```

`16 < 23`

Therefore:

```text
end = 7
```

---

### Step 3

```text
start = 6
end = 7

mid = 6
```

```text
row = 6/4 = 1
col = 6%4 = 2
```

```text
matrix[1][2] = 16
```

Target found ✅

```text
return true
```

---

# Method 1 vs Method 2

| Feature            | Method 1        | Method 2 ⭐       |
| ------------------ | --------------- | ---------------- |
| Approach           | Find row + BS   | 1D Binary Search |
| Binary Search      | On selected row | Whole matrix     |
| Time               | `O(n × log m)`  | `O(log(n*m))`    |
| Space              | `O(1)`          | `O(1)`           |
| Easy to understand | ✅               | ✅                |
| Preferred          | Good            | ⭐ Best           |

Since:

```text
log(n*m) = log n + log m
```

Method 2 is much more efficient when `n` is large.
