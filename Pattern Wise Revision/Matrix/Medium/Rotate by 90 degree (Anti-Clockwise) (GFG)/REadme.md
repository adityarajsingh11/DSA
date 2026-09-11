# 📝 GFG – Rotate Matrix by 90 Degree Anti-Clockwise

### GFG Link

[Rotate by 90 degree](https://www.geeksforgeeks.org/problems/rotate-by-90-degree-1587115621/1)

---

# Problem Statement

Given a **square matrix of size `n × n`**, rotate the matrix by **90 degrees in anti-clockwise direction**.

The rotation must be done **in-place**, meaning:

> We should not use another matrix.

### Example

```text
Input:

0  1  2
3  4  5
6  7  8
```

After 90° anti-clockwise rotation:

```text
2  5  8
1  4  7
0  3  6
```

---

# Core Concept ⭐

For **90° Anti-Clockwise Rotation**, use:

```text
Step 1 → Transpose
Step 2 → Reverse every COLUMN
```

```text
Original
   ↓
Transpose
   ↓
Reverse each column
   ↓
90° Anti-Clockwise
```

### Golden Formula

```text
90° Anti-Clockwise
= Transpose + Reverse Columns
```

---

# Step 1 – Transpose Matrix

Transpose means:

```cpp
swap(matrix[i][j], matrix[j][i]);
```

But we don't swap every element.

We only process the **upper triangular part**:

```cpp
for(int i = 0; i < n; i++){
    for(int j = i + 1; j < n; j++){
        swap(matrix[i][j], matrix[j][i]);
    }
}
```

### Why `j = i + 1`?

Because:

```text
matrix[i][j]
```

and

```text
matrix[j][i]
```

are the same pair.

If we process both sides, we'll swap them twice and get the original matrix back.

For example:

```text
swap(matrix[0][1], matrix[1][0])
```

is enough.

We don't need:

```text
swap(matrix[1][0], matrix[0][1])
```

again.

---

# Step 2 – Reverse Every Column

After transpose:

```text
0  3  6
1  4  7
2  5  8
```

For anti-clockwise rotation, reverse **each column**.

Column 0:

```text
0
1
2
```

becomes:

```text
2
1
0
```

Column 1:

```text
3
4
5
```

becomes:

```text
5
4
3
```

Column 2:

```text
6
7
8
```

becomes:

```text
8
7
6
```

Final:

```text
2  5  8
1  4  7
0  3  6
```

---

# Full Code

```cpp
class Solution {
public:
    void rotateMatrix(vector<vector<int>>& matrix) {

        int n = matrix.size();

        // Step 1: Transpose
        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        // Step 2: Reverse every column
        for(int j = 0; j < n; j++) {

            int start = 0;
            int end = n - 1;

            while(start < end) {
                swap(matrix[start][j], matrix[end][j]);

                start++;
                end--;
            }
        }
    }
};
```

---

# Dry Run 🔍

Consider:

```text
0  1  2
3  4  5
6  7  8
```

## Step 1: Transpose

We swap:

```text
matrix[0][1] ↔ matrix[1][0]

1 ↔ 3
```

Matrix:

```text
0  3  2
1  4  5
6  7  8
```

Next:

```text
matrix[0][2] ↔ matrix[2][0]

2 ↔ 6
```

Matrix:

```text
0  3  6
1  4  5
2  7  8
```

Next:

```text
matrix[1][2] ↔ matrix[2][1]

5 ↔ 7
```

Final transpose:

```text
0  3  6
1  4  7
2  5  8
```

---

# Step 2: Reverse Columns

### Column 0

```text
0
1
2
```

Swap:

```text
0 ↔ 2
```

Result:

```text
2  3  6
1  4  7
0  5  8
```

---

### Column 1

```text
3
4
5
```

Swap:

```text
3 ↔ 5
```

Result:

```text
2  5  6
1  4  7
0  3  8
```

---

### Column 2

```text
6
7
8
```

Swap:

```text
6 ↔ 8
```

Final:

```text
2  5  8
1  4  7
0  3  6
```

✅ 90° Anti-Clockwise rotation completed.

---

# Why Only Upper Triangular for Transpose? ⭐

Matrix:

```text
a  b  c
d  e  f
g  h  i
```

We need:

```text
a  d  g
b  e  h
c  f  i
```

Only these pairs need swapping:

```text
b ↔ d
c ↔ g
f ↔ h
```

These are the **upper triangular elements**:

```text
    b  c
       f
```

That's why:

```cpp
for(int i = 0; i < n; i++) {
    for(int j = i + 1; j < n; j++) {
```

---

# Anti-Clockwise vs Clockwise 🧠

This is very important for interviews.

### 90° Anti-Clockwise

```text
Transpose
    ↓
Reverse Columns
```

```text
0 1 2       0 3 6       2 5 8
3 4 5   →   1 4 7   →   1 4 7
6 7 8       2 5 8       0 3 6
```

### 90° Clockwise

```text
Transpose
    ↓
Reverse Rows
```

So remember:

```text
Anti-clockwise → Reverse Columns
Clockwise      → Reverse Rows
```

---

# Pattern Recognition ⭐

Whenever you see:

> **Rotate square matrix by 90°**

Think:

```text
          90° Rotation
               │
       ┌───────┴───────┐
       ↓               ↓
 Clockwise        Anti-clockwise
       ↓               ↓
 Transpose        Transpose
       ↓               ↓
Reverse Rows    Reverse Columns
```

---

# Complexity

### Time Complexity

Transpose:

```text
O(n²)
```

Reverse columns:

```text
O(n²)
```

Overall:

```text
O(n²)
```

### Space Complexity

No extra matrix is created.

```text
O(1)
```

This is called **in-place rotation**.


