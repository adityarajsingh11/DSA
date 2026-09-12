# 📝 LeetCode 73 – Set Matrix Zeroes

### LeetCode Link

[73. Set Matrix Zeroes](https://leetcode.com/problems/set-matrix-zeroes/)

### GFG Link

[Set Matrix Zeros](https://www.geeksforgeeks.org/problems/set-matrix-zeros/1)

---

# Problem Statement

Given a matrix, if any element is `0`, then set its **entire row and entire column to `0`**.

### Example

```text
Original:
1  1  1
1  0  1
1  1  1
```

Since:

```text
matrix[1][1] = 0
```

So row `1` and column `1` become `0`:

```text
1  0  1
0  0  0
1  0  1
```

---

# Core Concept ⭐

Suppose:

```text
1  2  3
4  0  6
7  8  9
```

When we find:

```text
0 → row 1
0 → column 1
```

we need to remember:

```text
row[1] = 1
col[1] = 1
```

Then later:

```text
if(row[i] == 1 || col[j] == 1)
    matrix[i][j] = 0;
```

There are two approaches:

```text
Approach 1 → Extra arrays
Approach 2 → Use matrix itself for marking
```

---

# 1️⃣ Using Extra Space

## Idea

Create two arrays:

```cpp
vector<int> row(n, 0);
vector<int> col(m, 0);
```

They tell us which rows and columns need to become zero.

### Full Code

```cpp
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        vector<int> row(n, 0);
        vector<int> col(m, 0);

        // Step 1: Mark rows and columns
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {

                if (matrix[i][j] == 0) {
                    row[i] = 1;
                    col[j] = 1;
                }
            }
        }

        // Step 2: Make marked rows/columns zero
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {

                if (row[i] || col[j]) {
                    matrix[i][j] = 0;
                }
            }
        }
    }
};
```

---

## How `row` and `col` work

Example:

```text
1  2  3
4  0  6
7  8  9
```

We find `0` at:

```text
i = 1
j = 1
```

So:

```cpp
row[1] = 1;
col[1] = 1;
```

Now:

```text
row = [0,1,0]
col = [0,1,0]
```

Then:

```cpp
if(row[i] || col[j])
```

means:

> Agar current cell ki row **ya** column marked hai, make it `0`.

Result:

```text
1  0  3
0  0  0
7  0  9
```

### Complexity

```text
Time  : O(n × m)
Space : O(n + m)
```

---

# 2️⃣ Without Extra Space ⭐

This is the **optimal approach**.

Instead of creating:

```cpp
vector<int> row;
vector<int> col;
```

we use the **first row and first column of the matrix itself** as marking arrays.

```text
row[] → matrix[i][0]

col[] → matrix[0][j]
```

But there is one problem:

## What about `matrix[0][0]`?

It belongs to **both**:

```text
first row
+
first column
```

So we need a separate variable:

```cpp
int col0 = 1;
```

---

# Full Code

```cpp
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        // matrix[i][0] → row marker
        // matrix[0][j] → column marker
        int col0 = 1;

        // Step 1: Mark rows and columns
        for (int i = 0; i < n; i++) {

            for (int j = 0; j < m; j++) {

                if (matrix[i][j] == 0) {

                    // Mark i-th row
                    matrix[i][0] = 0;

                    // Mark j-th column
                    if (j != 0) {
                        matrix[0][j] = 0;
                    }
                    else {
                        col0 = 0;
                    }
                }
            }
        }

        // Step 2: Set inner matrix to zero
        for (int i = 1; i < n; i++) {

            for (int j = 1; j < m; j++) {

                if (matrix[0][j] == 0 ||
                    matrix[i][0] == 0) {

                    matrix[i][j] = 0;
                }
            }
        }

        // Step 3: Handle first row
        if (matrix[0][0] == 0) {

            for (int j = 0; j < m; j++) {
                matrix[0][j] = 0;
            }
        }

        // Step 4: Handle first column
        if (col0 == 0) {

            for (int i = 0; i < n; i++) {
                matrix[i][0] = 0;
            }
        }
    }
};
```

---

# Why `col0` is needed? ⭐

This is the most important part of the optimal solution.

Suppose:

```text
1  2  3
4  5  6
0  8  9
```

There is `0` in the **first column**.

So:

```cpp
matrix[2][0] = 0;
```

This marks row `2`.

But we also need to remember:

> **First column itself has to become zero.**

If we simply use `matrix[0][0]`, we cannot separately remember first row and first column because that cell represents both.

Therefore:

```cpp
int col0 = 1;
```

is used specifically for the **first column**.

---

# Why `if(j != 0)`?

```cpp
if (j != 0)
    matrix[0][j] = 0;
else
    col0 = 0;
```

### If `j != 0`

The zero is in a normal column:

```text
column 1, 2, 3, ...
```

So we can mark it using:

```cpp
matrix[0][j] = 0;
```

### If `j == 0`

The zero is in the **first column**.

We cannot use:

```cpp
matrix[0][0]
```

to represent only the first column.

So:

```cpp
col0 = 0;
```

---

# Why Start From `1` in Step 2?

```cpp
for(int i = 1; i < n; i++) {
    for(int j = 1; j < m; j++) {
```

We intentionally skip:

```text
first row
first column
```

because they are being used as **markers**.

If we started from `0`, we could destroy our marker information before using it.

So:

```text
Step 1 → Mark
Step 2 → Process inner matrix
Step 3 → First row
Step 4 → First column
```

---

# Dry Run ⭐

Take:

```text
1  2  3
4  0  6
7  8  9
```

Initial:

```text
col0 = 1
```

Find:

```text
matrix[1][1] = 0
```

So:

```text
matrix[1][0] = 0
matrix[0][1] = 0
```

Matrix becomes:

```text
1  0  3
0  0  6
7  8  9
```

These are **markers**, not final answer yet.

Now process inner matrix:

```text
matrix[0][j] == 0
        OR
matrix[i][0] == 0
```

Therefore:

```text
1  0  3
0  0  0
7  0  9
```

`matrix[0][0] != 0`, so first row doesn't need to become completely zero.

`col0 == 1`, so first column doesn't need to become completely zero.

Final:

```text
1  0  3
0  0  0
7  0  9
```

---

# Solution Comparison

|                       | Extra Space | Without Extra Space ⭐ |
| --------------------- | ----------- | --------------------- |
| Row array             | Yes         | No                    |
| Column array          | Yes         | No                    |
| Uses matrix as marker | No          | Yes                   |
| Time                  | O(n×m)      | O(n×m)                |
| Space                 | O(n+m)      | **O(1)**              |
| Difficulty            | Easy        | Medium                |
| Interview             | Good        | **Preferred**         |

---

# 🧠 Quick Revision Notes

```text
Set Matrix Zeroes

EXTRA SPACE:
1. Create row[] and col[].
2. Find all zeroes.
3. Mark corresponding row/column.
4. Second traversal → make marked cells 0.

OPTIMAL:
1. Use first column as row markers.
2. Use first row as column markers.
3. Use col0 for first column.
4. Process matrix from [1][1].
5. Handle first row.
6. Handle first column.
```

---

### Complexity

**Extra-space:**

```text
Time  : O(n × m)
Space : O(n + m)
```

**Optimal:**

```text
Time  : O(n × m)
Space : O(1)
```
---
---
---

# 📝 Set Matrix Zeroes — Without `col0`

### Core Concept ⭐

* **First row** and **first column** ko markers ki tarah use karo.
* `matrix[i][0] = 0` → row `i` ko mark.
* `matrix[0][j] = 0` → column `j` ko mark.
* `firstRow` → original first row me `0` tha ya nahi.
* `firstCol` → original first column me `0` tha ya nahi.

### Steps

1. `firstRow` aur `firstCol` ka status pehle save karo.
2. `i=1, j=1` se traverse karke markers set karo.
3. Markers ke basis par inner matrix ko `0` karo.
4. Last me agar `firstRow == true` → first row zero.
5. Agar `firstCol == true` → first column zero.

### Why `firstRow/firstCol`?

`matrix[0][0]` **row 0 aur column 0 dono ka marker** hai, isliye ambiguity avoid karne ke liye unka original status separately store karna padta hai.

**Time:** `O(n × m)`
**Space:** `O(1)`

**Trick:**

> **First row + first column = markers, `firstRow` + `firstCol` = original status.**


```cpp

class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        bool firstRow = false;
        bool firstCol = false;

        // Step 1: Check if first row has 0
        for(int j = 0; j < m; j++) {
            if(matrix[0][j] == 0) {
                firstRow = true;
                break;
            }
        }

        // Step 2: Check if first column has 0
        for(int i = 0; i < n; i++) {
            if(matrix[i][0] == 0) {
                firstCol = true;
                break;
            }
        }

        // Step 3: Use first row and first column as markers
        for(int i = 1; i < n; i++) {
            for(int j = 1; j < m; j++) {

                if(matrix[i][j] == 0) {
                    matrix[i][0] = 0;  // mark row
                    matrix[0][j] = 0;  // mark column
                }
            }
        }

        // Step 4: Set inner matrix to 0 using markers
        for(int i = 1; i < n; i++) {
            for(int j = 1; j < m; j++) {

                if(matrix[i][0] == 0 || matrix[0][j] == 0) {
                    matrix[i][j] = 0;
                }
            }
        }

        // Step 5: If original first row had 0
        if(firstRow) {
            for(int j = 0; j < m; j++) {
                matrix[0][j] = 0;
            }
        }

        // Step 6: If original first column had 0
        if(firstCol) {
            for(int i = 0; i < n; i++) {
                matrix[i][0] = 0;
            }
        }
    }
};

```