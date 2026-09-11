# 📝 LeetCode 1572 — Matrix Diagonal Sum

### LeetCode Link

[1572. Matrix Diagonal Sum](https://leetcode.com/problems/matrix-diagonal-sum/)

---

# Problem Statement

Given a square matrix `n × n`, find the **sum of all elements on both diagonals**.

There are two diagonals:

### Primary Diagonal ↘️

```text
1  2  3
4  5  6
7  8  9
↑     ↑
```

Elements:

```text
mat[0][0]
mat[1][1]
mat[2][2]
```

General formula:

```cpp
mat[i][i]
```

---

### Secondary Diagonal ↙️

```text
1  2  3
4  5  6
7  8  9
      ↑
```

Elements:

```text
mat[0][2]
mat[1][1]
mat[2][0]
```

General formula:

```cpp
mat[i][n-1-i]
```

---

# Core Concept ⭐

For an `n × n` matrix:

```text
Primary diagonal:
mat[i][i]

Secondary diagonal:
mat[i][n-1-i]
```

Example:

```text id="f8qv4m"
1  2  3
4  5  6
7  8  9
```

Primary:

```text
1
   5
      9
```

Sum:

```text
1 + 5 + 9 = 15
```

Secondary:

```text
      3
   5
7
```

Sum:

```text
3 + 5 + 7 = 15
```

Total:

```text
15 + 15 = 30
```

---

# Your Code

```cpp
class Solution {
public:
    int diagonalSum(vector<vector<int>>& mat) {

        int n = mat.size();

        int primary = 0;

        for(int i = 0; i < n; i++) {
            primary += mat[i][i];
        }

        int secondary = 0;

        int i = 0;
        int j = n - 1;

        while(j >= 0) {
            secondary += mat[i][j];

            i++;
            j--;
        }

        int totalSum = primary + secondary;

        // Center element counted twice for odd matrix
        if(n % 2 == 1) {
            totalSum -= mat[n / 2][n / 2];
        }

        return totalSum;
    }
};
```

---

# 🔄 Dry Run

Consider:

```text id="j4gc6y"
1  2  3
4  5  6
7  8  9
```

`n = 3`

## Step 1 — Primary Diagonal

```cpp
primary += mat[i][i];
```

| `i` |         Element | Primary Sum |
| --: | --------------: | ----------: |
|   0 | `mat[0][0] = 1` |           1 |
|   1 | `mat[1][1] = 5` |           6 |
|   2 | `mat[2][2] = 9` |          15 |

So:

```text
primary = 15
```

---

## Step 2 — Secondary Diagonal

You use:

```cpp
int i = 0;
int j = n - 1;
```

For `n = 3`:

```text
i = 0
j = 2
```

Then:

```cpp
secondary += mat[i][j];

i++;
j--;
```

### Iteration 1

```text
mat[0][2] = 3
```

```text
secondary = 3
```

### Iteration 2

```text
mat[1][1] = 5
```

```text
secondary = 8
```

### Iteration 3

```text
mat[2][0] = 7
```

```text
secondary = 15
```

So:

```text
secondary = 15
```

---

# ⚠️ Important: Center Element

Now:

```text
primary + secondary
= 15 + 15
= 30
```

But look at the matrix:

```text
1  2  3
4  [5] 6
7  8  9
```

The center `5` belongs to **both diagonals**.

So `5` was counted twice:

```text
Primary   → 1 + 5 + 9
Secondary → 3 + 5 + 7
                 ↑
             counted twice
```

We need to subtract it once:

```cpp
totalSum -= mat[n / 2][n / 2];
```

For `n = 3`:

```text
n / 2 = 1

mat[1][1] = 5
```

Therefore:

```text
30 - 5 = 25
```

Final answer:

```text
25
```

---

# ⭐ Why Only for Odd `n`?

### Odd matrix

```text
3 × 3

1 2 3
4 5 6
7 8 9
```

Both diagonals meet at a **single center element**.

So subtract it once.

```cpp
if(n % 2 == 1)
```

---

### Even matrix

```text
4 × 4
```

```text
1  2  3  4
5  6  7  8
9 10 11 12
13 14 15 16
```

The two diagonals **don't have a common element**.

So:

```text
No duplicate → No subtraction
```

---

### 🎯 Interview Trick

> **Primary = `[i][i]`, Secondary = `[i][n-1-i]`; if `n` is odd, subtract the center once.**

### Complexity

```text
Time  : O(n)
Space : O(1)
```

Because we only visit the `n` diagonal positions, rather than all `n²` matrix elements.
