# 📝 GFG — Rotate a Matrix by 180 Counterclockwise

### GFG Link

[Rotate a Matrix by 180 Counterclockwise](https://www.geeksforgeeks.org/problems/rotate-a-matrix-by-180-counterclockwise/1)

---

# Problem Statement

Given an `n × n` matrix, rotate the matrix by **180° counterclockwise**.

### Example

Original:

```text
1  2  3
4  5  6
7  8  9
```

After 180° rotation:

```text
9  8  7
6  5  4
3  2  1
```

**Important:** 180° clockwise and 180° counterclockwise give the **same result**.

---

# Core Concept ⭐

Your approach is correct:

```text
180° Rotation
      ↓
Reverse every column
      ↓
Reverse every row
```

### Step 1 — Reverse every column

```text
1  2  3          7  8  9
4  5  6    →     4  5  6
7  8  9          1  2  3
```

### Step 2 — Reverse every row

```text
7  8  9          9  8  7
4  5  6    →     6  5  4
1  2  3          3  2  1
```

Final:

```text
9 8 7
6 5 4
3 2 1
```

---

# Full Code

```cpp
class Solution {
public:
    void rotateMatrix(vector<vector<int>>& matrix) {

        int n = matrix.size();

        // Step 1: Reverse every column
        for(int j = 0; j < n; j++) {

            int start = 0;
            int end = n - 1;

            while(start < end) {
                swap(matrix[start][j], matrix[end][j]);

                start++;
                end--;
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

# 🔄 Dry Run

Original:

```text
1  2  3
4  5  6
7  8  9
```

## Step 1: Reverse Columns

Column `0`:

```text
1
4
7
```

becomes:

```text
7
4
1
```

Column `1`:

```text
2
5
8
```

becomes:

```text
8
5
2
```

Column `2`:

```text
3
6
9
```

becomes:

```text
9
6
3
```

Matrix:

```text
7  8  9
4  5  6
1  2  3
```

---

## Step 2: Reverse Rows

```text
7 8 9  →  9 8 7
4 5 6  →  6 5 4
1 2 3  →  3 2 1
```

Final:

```text
9  8  7
6  5  4
3  2  1
```

---

# 🧠 Pattern to Remember

You now have three important matrix transformations:

| Rotation                 | Method                         |
| ------------------------ | ------------------------------ |
| **90° Clockwise**        | Transpose → Reverse Rows       |
| **90° Counterclockwise** | Transpose → Reverse Columns    |
| **180°**                 | Reverse Columns → Reverse Rows |

For 180° rotation, you can also simply:

```text
Reverse every row + Reverse row order
```

Both approaches produce the same result.

### Complexity

```text
Time  : O(n²)
Space : O(1)
```
