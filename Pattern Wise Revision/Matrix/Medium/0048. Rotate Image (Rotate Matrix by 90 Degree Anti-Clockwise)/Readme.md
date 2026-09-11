# 📝 LeetCode 48 — Rotate Image

### LeetCode Link

[48. Rotate Image](https://leetcode.com/problems/rotate-image/)

---

# Problem Statement

Given an `n × n` 2D matrix, **rotate the matrix 90 degrees clockwise**.

You must modify the matrix **in-place** if using the optimized method.

### Example

Original:

```text
1  2  3
4  5  6
7  8  9
```

After 90° clockwise rotation:

```text
7  4  1
8  5  2
9  6  3
```

---

# Method 1 ⭐ Using Extra Space

## Core Concept

For 90° clockwise rotation:

```text
matrix[i][j] → ans[j][n-1-i]
```

So we create another `n × n` matrix.

### Code

```cpp
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {

        int n = matrix.size();

        vector<vector<int>> ans(n, vector<int>(n));

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {

                ans[j][n - 1 - i] = matrix[i][j];

            }
        }

        // Copy back to original matrix
        matrix = ans;
    }
};
```

---

# 🔍 Why `ans[j][n-1-i]`?

Suppose:

```text
1  2  3
4  5  6
7  8  9
```

Take:

```text
matrix[0][0] = 1
```

Its new position:

```text
ans[0][2] = 1
```

Take:

```text
matrix[0][1] = 2
```

New position:

```text
ans[1][2] = 2
```

Take:

```text
matrix[0][2] = 3
```

New position:

```text
ans[2][2] = 3
```

So first row:

```text
1 2 3
```

becomes the **last column**:

```text
      1
      2
      3
```

That's exactly what a 90° clockwise rotation does.

### Formula

```text
Old position       New position

[i][j]       →     [j][n-1-i]
```

---

# 🔄 Dry Run

For:

```text
1 2 3
4 5 6
7 8 9
```

### `i = 0`

```text
j = 0
ans[0][2] = matrix[0][0] = 1

j = 1
ans[1][2] = matrix[0][1] = 2

j = 2
ans[2][2] = matrix[0][2] = 3
```

Result:

```text
0 0 1
0 0 2
0 0 3
```

### `i = 1`

```text
ans[0][1] = 4
ans[1][1] = 5
ans[2][1] = 6
```

Result:

```text
0 4 1
0 5 2
0 6 3
```

### `i = 2`

```text
ans[0][0] = 7
ans[1][0] = 8
ans[2][0] = 9
```

Final:

```text
7 4 1
8 5 2
9 6 3
```

### Complexity

```text
Time  : O(n²)
Space : O(n²)
```

---

# Method 2 ⭐ Without Extra Space

This is the **important interview approach**.

We can rotate the matrix using **2 steps**:

```text
Step 1 → Transpose
Step 2 → Reverse every row
```

---

# Core Concept ⭐

### Step 1: Transpose

```text
1 2 3        1 4 7
4 5 6   →    2 5 8
7 8 9         3 6 9
```

### Step 2: Reverse every row

```text
1 4 7        7 4 1
2 5 8   →    8 5 2
3 6 9         9 6 3
```

Final = **90° clockwise rotation**.

---

# Full Code

```cpp
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {

        int n = matrix.size();

        // Step 1: Transpose
        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        // Step 2: Reverse every row
        for(int i = 0; i < n; i++) {

            int start = 0;
            int end = n - 1;

            while(start < end) {
                swap(matrix[i][start], matrix[i][end]);

                start++;
                end--;
            }
        }
    }
};
```

---

# 🔄 Detailed Dry Run

Original:

```text
1 2 3
4 5 6
7 8 9
```

## Step 1 — Transpose

We swap only the elements **above the main diagonal**.

```cpp
for(int i = 0; i < n; i++) {
    for(int j = i + 1; j < n; j++) {
        swap(matrix[i][j], matrix[j][i]);
    }
}
```

### `i = 0`

`j = 1`

```text
swap(2, 4)
```

Matrix:

```text
1 4 3
2 5 6
7 8 9
```

`j = 2`

```text
swap(3, 7)
```

Matrix:

```text
1 4 7
2 5 6
3 8 9
```

### `i = 1`

`j = 2`

```text
swap(6, 8)
```

Matrix:

```text
1 4 7
2 5 8
3 6 9
```

Transpose complete.

---

# Step 2 — Reverse Every Row

Current:

```text
1 4 7
2 5 8
3 6 9
```

### Row 0

```text
1 4 7
↑   ↑
```

Swap `1` and `7`:

```text
7 4 1
```

### Row 1

```text
2 5 8
```

Reverse:

```text
8 5 2
```

### Row 2

```text
3 6 9
```

Reverse:

```text
9 6 3
```

Final:

```text
7 4 1
8 5 2
9 6 3
```

---

# 🧠 Why Transpose + Reverse Works?

Remember this simple rule:

```text
90° Clockwise Rotation
        ↓
    Transpose
        ↓
 Reverse every row
```

Example:

```text
Original          Transpose         Reverse Rows

1 2 3             1 4 7             7 4 1
4 5 6      →      2 5 8      →      8 5 2
7 8 9             3 6 9             9 6 3
```

---

# ⚠️ Why `j = i + 1` in Transpose?

Same concept as **LeetCode 867**.

We only swap one side of the diagonal:

```text
X X X
  X X
    X
```

Because:

```text
matrix[i][j] ↔ matrix[j][i]
```

If we swap both sides, the elements will be swapped **twice**.

So:

```cpp
j = i + 1
```

---

# ⚠️ Why Reverse Every Row?

After transpose:

```text
1 4 7
2 5 8
3 6 9
```

If we don't reverse rows, we only have the **transpose**, not the rotation.

Reverse:

```text
1 4 7 → 7 4 1
2 5 8 → 8 5 2
3 6 9 → 9 6 3
```

Now it becomes 90° clockwise rotated.

---

# Method 1 vs Method 2

|              | Extra Space             | In-Place                           |
| ------------ | ----------------------- | ---------------------------------- |
| Approach     | Direct position mapping | Transpose + Reverse                |
| Formula      | `ans[j][n-1-i]`         | `swap(matrix[i][j], matrix[j][i])` |
| Extra matrix | ✅ Yes                   | ❌ No                               |
| Time         | O(n²)                   | O(n²)                              |
| Space        | O(n²)                   | **O(1)**                           |
| Interview    | Basic                   | ⭐ Preferred                        |
