# 📝 GFG — Sums of i-th Row and i-th Column

### GFG Link

[Sums of i-th row and i-th column](https://www.geeksforgeeks.org/problems/sums-of-i-th-row-and-i-th-column3054/1)

---

# Problem Statement

Given a matrix, check whether the **sum of the i-th row is equal to the sum of the i-th column** for every valid `i`.

For a matrix of size:

```text
N × M
```

we can compare only those indices `i` for which **both row `i` and column `i` exist**.

Therefore:

```cpp
int limit = min(N, M);
```

---

# Core Concept ⭐

For each `i`:

```text
Row i → mat[i][j]

Column i → mat[j][i]
```

The important thing to understand is:

### Row `i`

`i` remains fixed, `j` changes:

```cpp
mat[i][j]
```

Example:

```text
1  2  3
4  5  6
7  8  9
```

For `i = 1`:

```text
mat[1][0] = 4
mat[1][1] = 5
mat[1][2] = 6
```

So row sum:

```text
4 + 5 + 6 = 15
```

---

### Column `i`

Here `i` remains fixed as the **column index**, while `j` changes as the **row index**:

```cpp
mat[j][i]
```

For `i = 1`:

```text
mat[0][1] = 2
mat[1][1] = 5
mat[2][1] = 8
```

So column sum:

```text
2 + 5 + 8 = 15
```

### ⭐ Remember

```text
Row i    → mat[i][j]
Column i → mat[j][i]
```

---

# Code

```cpp
class Solution {
public:
    bool sumOfRowCol(vector<vector<int>> &mat) {

        int N = mat.size();
        int M = mat[0].size();

        int limit = min(N, M);

        for(int i = 0; i < limit; i++) {

            int rowSum = 0;
            int colSum = 0;

            // Row i sum
            for(int j = 0; j < M; j++) {
                rowSum += mat[i][j];
            }

            // Column i sum
            for(int j = 0; j < N; j++) {
                colSum += mat[j][i];
            }

            if(rowSum != colSum)
                return false;
        }

        return true;
    }
};
```

---

# 🔄 Dry Run

Consider:

```text
1  2  3
2  4  6
3  6  9
```

Here:

```text
N = 3
M = 3

limit = min(3,3) = 3
```

### `i = 0`

Row `0`:

```text
1 + 2 + 3 = 6
```

Column `0`:

```text
1 + 2 + 3 = 6
```

Equal ✅

---

### `i = 1`

Row `1`:

```text
2 + 4 + 6 = 12
```

Column `1`:

```text
2 + 4 + 6 = 12
```

Equal ✅

---

### `i = 2`

Row `2`:

```text
3 + 6 + 9 = 18
```

Column `2`:

```text
3 + 6 + 9 = 18
```

Equal ✅

Therefore:

```text
return true
```

---

# ⭐ Why `min(N, M)`?

This is important for a **non-square matrix**.

Suppose:

```text
2 × 4
```

```text
1 2 3 4
5 6 7 8
```

Rows:

```text
Row 0 ✅
Row 1 ✅
Row 2 ❌ doesn't exist
Row 3 ❌ doesn't exist
```

Columns:

```text
Column 0 ✅
Column 1 ✅
Column 2 ✅
Column 3 ✅
```

We can compare:

```text
Row 0 ↔ Column 0
Row 1 ↔ Column 1
```

Therefore:

```cpp
limit = min(2, 4);
       = 2;
```

So loop:

```cpp
for(int i = 0; i < limit; i++)
```

runs only for `i = 0, 1`.

---

# Complexity

For every `i`, we traverse one row and one column:

```text
Time  : O(min(N,M) × (N+M))
Space : O(1)
```

For a square `N × N` matrix:

```text
Time  : O(N²)
Space : O(1)
```

### 🎯 Interview Trick

> **Row `i` → `mat[i][j]`; Column `i` → `mat[j][i]`.**
