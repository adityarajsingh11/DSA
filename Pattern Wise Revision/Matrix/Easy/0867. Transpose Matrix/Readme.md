# 📝 LeetCode 867 — Transpose Matrix

### LeetCode Link

[Transpose Matrix](https://leetcode.com/problems/transpose-matrix/)

### GFG Link

[Transpose of Matrix](https://www.geeksforgeeks.org/problems/transpose-of-matrix-1587115621/1)

---

# Problem Statement

Given an `m × n` matrix, return its **transpose**.

In transpose:

```text
matrix[i][j]  →  result[j][i]
```

That means **rows become columns** and **columns become rows**.

### Example

```text
Original (2 × 3)

1  2  3
4  5  6
```

Transpose:

```text
1  4
2  5
3  6
```

So:

```text
2 × 3  →  3 × 2
```

---

# Core Concept ⭐

Transpose ka simple rule:

```text
matrix[i][j] → matrix[j][i]
```

But **non-square matrix (`m × n`)** ke case mein directly swap nahi kar sakte, because dimensions change ho jaati hain.

So we create a new matrix:

```text
Original : m × n
Result   : n × m
```

### Your Code

```cpp
class Solution {
public:
    vector<vector<int>> transpose(vector<vector<int>>& matrix) {

        int m = matrix.size();        // rows
        int n = matrix[0].size();     // columns

        vector<vector<int>> result(n, vector<int>(m));

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {

                result[j][i] = matrix[i][j];

            }
        }

        return result;
    }
};
```

---

# 🔍 Why `result(n, vector<int>(m))`?

Suppose:

```text
matrix = 2 × 3
```

```text
1 2 3
4 5 6
```

Here:

```text
m = 2
n = 3
```

Transpose will be:

```text
3 × 2
```

Therefore:

```cpp
vector<vector<int>> result(n, vector<int>(m));
```

means:

```text
result = 3 rows × 2 columns
```

---

# 🔄 Dry Run

Original:

```text
1  2  3
4  5  6
```

### `i = 0`

```text
j = 0

result[0][0] = matrix[0][0]
             = 1
```

```text
j = 1

result[1][0] = matrix[0][1]
             = 2
```

```text
j = 2

result[2][0] = matrix[0][2]
             = 3
```

Result:

```text
1  -
2  -
3  -
```

### `i = 1`

```text
j = 0

result[0][1] = matrix[1][0]
             = 4
```

```text
j = 1

result[1][1] = matrix[1][1]
             = 5
```

```text
j = 2

result[2][1] = matrix[1][2]
             = 6
```

Final:

```text
1  4
2  5
3  6
```

---

# ⭐ Important Pattern

For a matrix problem, always identify:

```cpp
int m = matrix.size();       // rows
int n = matrix[0].size();    // columns
```

Then:

```text
Original     Transpose

m × n   →    n × m
```

And the main transformation is:

```cpp
result[j][i] = matrix[i][j];
```

---

# 🟢 Without Extra Matrix — Only for `n × n`

For a **square matrix**:

```text
n × n
```

we don't need a separate matrix.

We can transpose **in-place** by swapping:

```cpp
matrix[i][j]
↕
matrix[j][i]
```

### Code

```cpp
class Solution {
public:
    vector<vector<int>> transpose(vector<vector<int>>& mat) {

        int n = mat.size();

        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {

                swap(mat[i][j], mat[j][i]);

            }
        }

        return mat;
    }
};
```

---

# ⭐ Why `j = i + 1`?

Suppose:

```text
1  2  3
4  5  6
7  8  9
```

We only need to swap the **upper triangle**:

```text
1  2  3
   5  6
      9
```

Because:

```text
matrix[0][1] ↔ matrix[1][0]
matrix[0][2] ↔ matrix[2][0]
matrix[1][2] ↔ matrix[2][1]
```

If we also traverse the lower triangle, we'd swap the same elements **again**, bringing the matrix back to its original form.

That's why:

```cpp
for(int i = 0; i < n; i++) {
    for(int j = i + 1; j < n; j++) {
        swap(mat[i][j], mat[j][i]);
    }
}
```

---

# 🔄 In-Place Dry Run

```text
Original

1 2 3
4 5 6
7 8 9
```

### `i = 0`

`j = 1`

```text
swap(mat[0][1], mat[1][0])

1 4 3
2 5 6
7 8 9
```

`j = 2`

```text
swap(mat[0][2], mat[2][0])

1 4 7
2 5 6
3 8 9
```

### `i = 1`

`j = 2`

```text
swap(mat[1][2], mat[2][1])

1 4 7
2 5 8
3 6 9
```

Final transpose:

```text
1 4 7
2 5 8
3 6 9
```

---

# 🧠 Difference Between Both

|                        | `m × n` Matrix                | `n × n` Matrix               |
| ---------------------- | ----------------------------- | ---------------------------- |
| Method                 | Create result matrix          | In-place swap                |
| Formula                | `result[j][i] = matrix[i][j]` | `swap(mat[i][j], mat[j][i])` |
| Extra Matrix           | ✅ Yes                         | ❌ No                         |
| Space                  | O(m × n)                      | O(1) auxiliary               |
| Time                   | O(m × n)                      | O(n²)                        |
| Can dimensions change? | ✅ Yes                         | Not applicable               |
| Main idea              | Copy transposed positions     | Swap across diagonal         |

---

# 🎯 Pattern Recognition

### If matrix is rectangular:

```text
m × n
```

Use:

```cpp
result[j][i] = matrix[i][j];
```

### If matrix is square:

```text
n × n
```

Use:

```cpp
swap(mat[i][j], mat[j][i]);
```

with:

```cpp
j = i + 1
```
