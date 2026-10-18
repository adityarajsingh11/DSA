# 📝 LeetCode 1901 — Find a Peak Element II

#### Leetcode Link
[1901. Find a Peak Element II](https://leetcode.com/problems/find-a-peak-element-ii/)


#### GFG Link
[Find the Peak Element in a 2D Matrix](https://www.geeksforgeeks.org/problems/find-the-peak-element-in-a-2d-matrix/1). 


## Problem Statement

You are given an `m × n` matrix. Find any **peak element** and return its position `{row, column}`.

An element is a peak if it is **strictly greater than its four adjacent neighbors**: top, bottom, left, and right.

**Important points:**

* You can move only in four directions: up, down, left, right.
* Diagonal elements are not considered.
* The matrix uses 0-based indexing.
* The problem guarantees that adjacent elements are different.

### Example

```text
mat = [
    [1, 4, 3],
    [6, 5, 2],
    [7, 8, 9]
]
```

One possible peak is `9` at position `{2, 2}`.

```text
          2
          |
    8 — [9]
          |
      No right neighbor
```

Check the neighbors of `9`:

* Top = `2`
* Bottom = `-1` (no neighbor)
* Left = `8`
* Right = `-1` (no neighbor)

Since `9 > 2`, `9 > 8`, and the missing neighbors are treated as smaller, **`9` is a peak**.

---

# Method 1: Brute Force Approach

## Core Concept

Check every element of the matrix one by one.

For each element, compare it with its four neighbors:

1. Top
2. Bottom
3. Left
4. Right

If the current element is greater than all four neighbors, return its position.

If it is not a peak, move to the next element.

### C++ Code

```cpp
class Solution {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                int current = mat[i][j];

                int top, bottom, left, right;

                if (i > 0)
                    top = mat[i - 1][j];
                else
                    top = -1;

                if (i < m - 1)
                    bottom = mat[i + 1][j];
                else
                    bottom = -1;

                if (j > 0)
                    left = mat[i][j - 1];
                else
                    left = -1;

                if (j < n - 1)
                    right = mat[i][j + 1];
                else
                    right = -1;

                if (current > top &&
                    current > bottom &&
                    current > left &&
                    current > right) {

                    return {i, j};
                }
            }
        }

        return {-1, -1};
    }
};
```

## Dry Run

Consider this matrix:

```text
mat = [
    [1,  4, 3],
    [6,  5, 2],
    [7,  8, 9]
]
```

Here, `m = 3` and `n = 3`.

We start checking from the top-left corner.

### Step 1: Check `mat[0][0] = 1`

```text
[1, 4, 3]
[6, 5, 2]
[7, 8, 9]
```

| Neighbor | Value |
| -------- | ----: |
| Top      |    -1 |
| Bottom   |     6 |
| Left     |    -1 |
| Right    |     4 |
| Current  |     1 |

Check:

```cpp
1 > -1 && 1 > 6 && 1 > -1 && 1 > 4
```

The condition is false because `1 > 6` is false.

Therefore, `1` is not a peak.

### Step 2: Check `mat[0][1] = 4`

```text
[1, 4, 3]
[6, 5, 2]
[7, 8, 9]
```

| Neighbor | Value |
| -------- | ----: |
| Top      |    -1 |
| Bottom   |     5 |
| Left     |     1 |
| Right    |     3 |
| Current  |     4 |

Check:

```cpp
4 > -1 && 4 > 5 && 4 > 1 && 4 > 3
```

The condition is false because `4 > 5` is false.

Therefore, `4` is not a peak.

### Step 3: Check `mat[0][2] = 3`

| Neighbor | Value |
| -------- | ----: |
| Top      |    -1 |
| Bottom   |     2 |
| Left     |     4 |
| Right    |    -1 |
| Current  |     3 |

Check:

```cpp
3 > -1 && 3 > 2 && 3 > 4 && 3 > -1
```

The condition is false because `3 > 4` is false.

Therefore, `3` is not a peak.

### Step 4: Check `mat[1][0] = 6`

| Neighbor | Value |
| -------- | ----: |
| Top      |     1 |
| Bottom   |     7 |
| Left     |    -1 |
| Right    |     5 |
| Current  |     6 |

Check:

```cpp
6 > 1 && 6 > 7 && 6 > -1 && 6 > 5
```

The condition is false because `6 > 7` is false.

Therefore, `6` is not a peak.

### Step 5: Check `mat[1][1] = 5`

| Neighbor | Value |
| -------- | ----: |
| Top      |     4 |
| Bottom   |     8 |
| Left     |     6 |
| Right    |     2 |
| Current  |     5 |

Check:

```cpp
5 > 4 && 5 > 8 && 5 > 6 && 5 > 2
```

The condition is false because `5 > 8` and `5 > 6` are false.

Therefore, `5` is not a peak.

### Step 6: Check `mat[1][2] = 2`

| Neighbor | Value |
| -------- | ----: |
| Top      |     3 |
| Bottom   |     9 |
| Left     |     5 |
| Right    |    -1 |
| Current  |     2 |

Check:

```cpp
2 > 3 && 2 > 9 && 2 > 5 && 2 > -1
```

The condition is false.

Therefore, `2` is not a peak.

### Step 7: Check `mat[2][0] = 7`

| Neighbor | Value |
| -------- | ----: |
| Top      |     6 |
| Bottom   |    -1 |
| Left     |    -1 |
| Right    |     8 |
| Current  |     7 |

Check:

```cpp
7 > 6 && 7 > -1 && 7 > -1 && 7 > 8
```

The condition is false because `7 > 8` is false.

Therefore, `7` is not a peak.

### Step 8: Check `mat[2][1] = 8`

| Neighbor | Value |
| -------- | ----: |
| Top      |     5 |
| Bottom   |    -1 |
| Left     |     7 |
| Right    |     9 |
| Current  |     8 |

Check:

```cpp
8 > 5 && 8 > -1 && 8 > 7 && 8 > 9
```

The condition is false because `8 > 9` is false.

Therefore, `8` is not a peak.

### Step 9: Check `mat[2][2] = 9`

```text
[1, 4, 3]
[6, 5, 2]
[7, 8, 9]
```

| Neighbor | Value |
| -------- | ----: |
| Top      |     2 |
| Bottom   |    -1 |
| Left     |     8 |
| Right    |    -1 |
| Current  |     9 |

Check:

```cpp
9 > 2 && 9 > -1 && 9 > 8 && 9 > -1
```

Every condition is true!

Therefore:

```cpp
return {2, 2};
```

**Answer: `{2, 2}`**

## Complexity Analysis

Let `m` be the number of rows and `n` be the number of columns.

* **Time Complexity:** `O(m × n)` — in the worst case, every matrix element is checked.
* **Space Complexity:** `O(1)` — only a few variables are used.

---

# Method 2: Optimized Approach Using Binary Search

**Main concept: Binary Search on Columns**

Instead of checking every element, we use binary search to eliminate approximately half of the columns in each iteration.

This is the most important method to understand.

## Core Idea

Suppose we have this matrix:

```text
[
    [10, 20, 15],
    [21, 30, 14],
    [ 7, 16, 32]
]
```

There are three columns:

```text
Column 0    Column 1    Column 2
   10          20          15
   21          30          14
    7          16          32
```

We will apply binary search on the columns.

In every iteration, we do three things:

**Step 1:** Find the middle column.

**Step 2:** Find the maximum element in that column.

**Step 3:** Compare that element with its left and right neighbors.

Based on the comparison, we either return the peak or move to one side.

### Why find the maximum element in the middle column?

Suppose the middle column is:

```text
20
30  <-- Maximum element
16
```

Because `30` is the maximum element in its column, it is greater than its top and bottom neighbors.

Therefore, we only need to compare `30` with its **left and right neighbors**.

If `30` is greater than both, it is a peak.

Otherwise, we move toward a larger horizontal neighbor.

This reduces the work significantly.

---

## C++ Code

```cpp
class Solution {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {

        int rows = mat.size();
        int cols = mat[0].size();

        int left = 0;
        int right = cols - 1;

        while (left <= right) {

            int midCol = left + (right - left) / 2;

            // Step 1: Find the maximum element in midCol
            int maxRow = 0;

            for (int r = 0; r < rows; r++) {
                if (mat[r][midCol] > mat[maxRow][midCol]) {
                    maxRow = r;
                }
            }

            int midVal = mat[maxRow][midCol];

            int leftVal = -1;
            int rightVal = -1;

            // Step 2: Get left and right neighbors
            if (midCol > 0) {
                leftVal = mat[maxRow][midCol - 1];
            }

            if (midCol < cols - 1) {
                rightVal = mat[maxRow][midCol + 1];
            }

            // Step 3: Check whether the current element is a peak
            if (midVal > leftVal && midVal > rightVal) {
                return {maxRow, midCol};
            }

            // Left neighbor is greater: search left
            else if (leftVal > midVal) {
                right = midCol - 1;
            }

            // Otherwise, search right
            else {
                left = midCol + 1;
            }
        }

        return {-1, -1};
    }
};
```

**Note:** The code uses `-1` for missing neighbors because the problem guarantees positive matrix values. For a matrix that may contain negative values, use `INT_MIN` instead.

---

# Dry Run of Method 2

Consider this matrix:

```text
mat = [
    [10, 20, 15],
    [21, 30, 14],
    [ 7, 16, 32]
]
```

Matrix dimensions:

```text
rows = 3
cols = 3
```

Initially:

```cpp
left = 0;
right = cols - 1;  // 2
```

So:

```text
left = 0
right = 2
```

Our binary search will operate on the column indices.

## Iteration 1

### Step 1: Find the middle column

Formula:

```cpp
midCol = left + (right - left) / 2;
```

Substitute the values:

```text
midCol = 0 + (2 - 0) / 2
       = 1
```

Therefore, we select **column 1**.

```text
             midCol
                |
Column 0   Column 1   Column 2
   10         20         15
   21         30         14
    7         16         32
```

### Step 2: Find the maximum element in column 1

Our code:

```cpp
int maxRow = 0;

for (int r = 0; r < rows; r++) {
    if (mat[r][midCol] > mat[maxRow][midCol]) {
        maxRow = r;
    }
}
```

We check each row in column `1`.

**Initially:**

```cpp
maxRow = 0;
```

So:

```text
mat[maxRow][midCol] = mat[0][1] = 20
```

Now check each row:

| `r` | `mat[r][1]` | Current maximum | Comparison        | `maxRow` |
| --: | ----------: | --------------: | ----------------- | -------: |
|   0 |          20 |              20 | `20 > 20` → false |        0 |
|   1 |          30 |              20 | `30 > 20` → true  |        1 |
|   2 |          16 |              30 | `16 > 30` → false |        1 |

At the end:

```cpp
maxRow = 1;
```

Therefore:

```cpp
midVal = mat[maxRow][midCol];
       = mat[1][1];
       = 30;
```

We have found the maximum element in the middle column.

```text
[10, 20, 15]
[21, 30, 14]  <-- midVal = 30
[ 7, 16, 32]
```

### Step 3: Find the left and right neighbors

Our current position is:

```text
maxRow = 1
midCol = 1
```

The current element is `30`.

**Left neighbor:**

```cpp
leftVal = mat[maxRow][midCol - 1];
        = mat[1][0];
        = 21;
```

**Right neighbor:**

```cpp
rightVal = mat[maxRow][midCol + 1];
         = mat[1][2];
         = 14;
```

So:

```text
leftVal  = 21
midVal   = 30
rightVal = 14
```

Visual representation:

```text
         20
          |
21  <--  30  -->  14
          |
         16
```

Remember: `30` is already greater than its top (`20`) and bottom (`16`) neighbors because it is the maximum in column `1`.

We only need to check the horizontal neighbors.

### Step 4: Check the peak condition

```cpp
if (midVal > leftVal && midVal > rightVal)
```

Substitute the values:

```text
30 > 21  → true
30 > 14  → true
```

Therefore:

```text
true && true = true
```

The condition succeeds!

The code executes:

```cpp
return {maxRow, midCol};
```

Substituting the indices:

```cpp
return {1, 1};
```

**Final answer: `{1, 1}`**

The element `30` is a peak because it is greater than all four adjacent neighbors:

| Direction | Neighbor | Is `30` greater? |
| --------- | -------: | ---------------- |
| Top       |       20 | Yes              |
| Bottom    |       16 | Yes              |
| Left      |       21 | Yes              |
| Right     |       14 | Yes              |

**Important:** This example returns immediately in the first iteration. To understand binary search movement, let's examine a second example where the algorithm must move to another column.

---

# Dry Run: When Binary Search Moves to Another Column

Consider:

```text
mat = [
    [ 1,  4,  3],
    [ 6,  5,  2],
    [ 7,  8,  9]
]
```

Initially:

```text
left = 0
right = 2
```

## Iteration 1: Middle column

Calculate:

```text
midCol = 0 + (2 - 0) / 2
       = 1
```

Middle column:

```text
4
5
8  <-- Maximum
```

Find the maximum element:

| Row | Value in column 1 |
| --: | ----------------: |
|   0 |                 4 |
|   1 |                 5 |
|   2 |                 8 |

The maximum is `8`, located at:

```cpp
maxRow = 2;
midCol = 1;
midVal = 8;
```

Now check its horizontal neighbors.

```text
[1, 4, 3]
[6, 5, 2]
[7, 8, 9]
       ^
```

For `8`:

```cpp
leftVal = mat[2][0] = 7;
rightVal = mat[2][2] = 9;
```

Therefore:

```text
leftVal  = 7
midVal   = 8
rightVal = 9
```

### Check the peak condition

```cpp
if (midVal > leftVal && midVal > rightVal)
```

Substitute:

```text
8 > 7  → true
8 > 9  → false
```

Therefore, `8` is not a peak.

### Check the `else if` condition

```cpp
else if (leftVal > midVal)
```

Substitute:

```text
7 > 8 → false
```

So, the `else if` block does not execute.

### Now execute `else`

```cpp
else {
    left = midCol + 1;
}
```

**Why does `else` execute?**

* `8` is not a peak.
* The left neighbor is not greater than `8`.
* Because adjacent elements are different, the right neighbor must be greater than `8`.

Here:

```text
rightVal = 9
midVal = 8

9 > 8
```

Therefore, we move to the right side.

```cpp
left = midCol + 1;
     = 1 + 1;
     = 2;
```

Updated boundaries:

```text
left = 2
right = 2
```

**We have eliminated columns 0 and 1 from further consideration.**

The remaining search space is:

```text
Column 2
   3
   2
   9  <-- Search continues here
```

## Iteration 2: Search the remaining column

Current values:

```text
left = 2
right = 2
```

Calculate:

```text
midCol = left + (right - left) / 2
       = 2 + (2 - 2) / 2
       = 2
```

Therefore:

```text
midCol = 2
```

Column 2:

```text
3
2
9
```

The maximum element is `9`, at row `2`.

Therefore:

```cpp
maxRow = 2;
midVal = mat[2][2];  // 9
```

Now find its neighbors.

**Left neighbor:**

```cpp
leftVal = mat[2][1];
// 8
```

**Right neighbor:**

Column 2 is the last column, so no right neighbor exists.

```cpp
rightVal = -1;
```

Now:

```text
leftVal  = 8
midVal   = 9
rightVal = -1
```

### Check the peak condition

```cpp
if (midVal > leftVal && midVal > rightVal)
```

Substitute:

```text
9 > 8   → true
9 > -1  → true
```

Both conditions are true.

Therefore:

```cpp
return {maxRow, midCol};
```

The answer is:

```cpp
return {2, 2};
```

**Final answer: `{2, 2}`**


---

# Understanding the Three Conditions

This is the most important part of your optimized code.

```cpp
if (midVal > leftVal && midVal > rightVal) {
    return {maxRow, midCol};
}
else if (leftVal > midVal) {
    right = midCol - 1;
}
else {
    left = midCol + 1;
}
```

### Case 1: The current element is a peak

```cpp
if (midVal > leftVal && midVal > rightVal)
```

Example:

```text
leftVal = 21
midVal = 30
rightVal = 14
```

Since `30` is greater than both horizontal neighbors, return its position.

We already know that it is greater than its vertical neighbors because it is the maximum element in its column.

### Case 2: The left neighbor is greater

```cpp
else if (leftVal > midVal) {
    right = midCol - 1;
}
```

Example:

```text
leftVal = 35
midVal = 30
rightVal = 20
```

Since the left neighbor is greater, move toward the left side.

```cpp
right = midCol - 1;
```

This eliminates the current middle column and all columns to its right.

### Case 3: The `else` condition

```cpp
else {
    left = midCol + 1;
}
```

This executes when:

1. The current element is not a peak.
2. The left neighbor is not greater than the current element.

Because adjacent elements are different, the left neighbor must be smaller. And since the current element is not a peak, its right neighbor must be greater.

Therefore:

```text
rightVal > midVal
```

We move to the right:

```cpp
left = midCol + 1;
```

**Remember:** The `else` does not explicitly check `rightVal > midVal`. That condition follows logically from the previous checks and the problem's guarantee that adjacent elements are different.

---

# Why Does Binary Search Work?

Suppose the maximum element in the middle column is `30`.

```text
          20
           |
21  <--   30  -->  35
           |
          16
```

Here, `35` is greater than `30`.

Because `30` is the maximum in its column, its vertical neighbors are smaller. But `35` on the right is larger.

If we move from `30` toward `35`, we can find a peak on that side: following a path of strictly increasing adjacent elements must eventually reach a cell with no larger neighbor, which is a peak.

The same reasoning applies if the left neighbor is larger.

This is why we can eliminate approximately half of the columns at every iteration.

---

# Complexity Comparison

Let `m` be the number of rows and `n` be the number of columns.

| Approach      | Time Complexity | Auxiliary Space | Reason                                       |
| ------------- | --------------- | --------------- | -------------------------------------------- |
| Brute Force   | `O(m × n)`      | `O(1)`          | May inspect every cell                       |
| Binary Search | `O(m × log n)`  | `O(1)`          | Scans one column per binary search iteration |

**Why is the optimized time complexity `O(m × log n)`?**

* Finding the maximum in one column takes `O(m)`.
* Binary search takes `O(log n)` iterations.
* Each iteration scans one column.

Therefore:

```text
O(m) × O(log n) = O(m log n)
```
