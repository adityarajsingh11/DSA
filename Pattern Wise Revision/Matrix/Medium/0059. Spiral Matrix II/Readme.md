# 📝 LeetCode 59 – Spiral Matrix II

### LeetCode Link

[59. Spiral Matrix II](https://leetcode.com/problems/spiral-matrix-ii/)

### GFG Link

No exact GFG equivalent is needed here. This is essentially the **reverse concept of Spiral Matrix (LeetCode 54)**: instead of reading a matrix in spiral order, we **fill** it in spiral order.

---

# Problem Statement

Given an integer `n`, create an `n × n` matrix and fill it with numbers from **1 to `n²`** in **spiral order**.

### Example

For:

```text
n = 3
```

We have to fill:

```text
1 → 2 → 3
        ↓
4 → 5 → 6
↑       ↓
7 ← 8 ← 9
```

Final matrix:

```text
1  2  3
8  9  4
7  6  5
```

---

# Core Concept ⭐

This question uses the **same boundary concept as LeetCode 54 – Spiral Matrix**.

### Difference:

**LeetCode 54:**

```text
Matrix → Read elements → Spiral order
```

**LeetCode 59:**

```text
Numbers 1...n² → Fill matrix → Spiral order
```

So the main pattern is:

> **4 Boundaries + 4 Directions + Shrink Boundaries**

---

# 4 Boundaries

We maintain four boundaries:

```cpp
int top = 0;
int bottom = n - 1;

int left = 0;
int right = n - 1;
```

For `n = 3`:

```text
       left       right
         ↓          ↓
top →   [ ][ ][ ]
        [ ][ ][ ]
bottom→ [ ][ ][ ]
```

Initially:

```text
top = 0
bottom = 2
left = 0
right = 2
```

---

# Spiral Filling Order

Every layer has **4 steps**:

```text
1. Left → Right
2. Top → Bottom
3. Right → Left
4. Bottom → Top
```

After completing each direction, we shrink that boundary.

```text
Left → Right     → top++
Top → Bottom     → right--
Right → Left     → bottom--
Bottom → Top     → left++
```

---

# Full Code

```cpp
class Solution {
public:
    vector<vector<int>> generateMatrix(int n) {

        vector<vector<int>> mat(n, vector<int>(n, 0));

        int top = 0, bottom = n - 1;
        int left = 0, right = n - 1;

        int num = 1;

        while (top <= bottom && left <= right) {

            // left → right
            for (int j = left; j <= right; j++) {
                mat[top][j] = num++;
            }
            top++;

            // top → bottom
            for (int i = top; i <= bottom; i++) {
                mat[i][right] = num++;
            }
            right--;

            // right → left
            if (top <= bottom) {
                for (int j = right; j >= left; j--) {
                    mat[bottom][j] = num++;
                }
                bottom--;
            }

            // bottom → top
            if (left <= right) {
                for (int i = bottom; i >= top; i--) {
                    mat[i][left] = num++;
                }
                left++;
            }
        }

        return mat;
    }
};
```

---

# Step-by-Step Explanation

## 1. Create Matrix

```cpp
vector<vector<int>> mat(n, vector<int>(n, 0));
```

For `n = 3`:

```text
0 0 0
0 0 0
0 0 0
```

We will fill this matrix with:

```text
1 2 3 4 5 6 7 8 9
```

---

## 2. Initialize Boundaries

```cpp
int top = 0, bottom = n - 1;
int left = 0, right = n - 1;
```

For `n = 3`:

```text
top = 0
bottom = 2
left = 0
right = 2
```

And:

```cpp
int num = 1;
```

`num` tells us which number should be inserted next.

---

# Step 1️⃣ → Left to Right

```cpp
for (int j = left; j <= right; j++) {
    mat[top][j] = num++;
}
top++;
```

Initially:

```text
top = 0
left = 0
right = 2
```

So:

```text
mat[0][0] = 1
mat[0][1] = 2
mat[0][2] = 3
```

Matrix:

```text
1 2 3
0 0 0
0 0 0
```

Now the first row is completed.

Therefore:

```cpp
top++;
```

So:

```text
top = 1
```

---

# Step 2️⃣ → Top to Bottom

```cpp
for (int i = top; i <= bottom; i++) {
    mat[i][right] = num++;
}
right--;
```

Current:

```text
top = 1
bottom = 2
right = 2
```

Fill the right column:

```text
mat[1][2] = 4
mat[2][2] = 5
```

Matrix:

```text
1 2 3
0 0 4
0 0 5
```

Now right column is completed.

So:

```cpp
right--;
```

Now:

```text
right = 1
```

---

# Step 3️⃣ → Right to Left

```cpp
if (top <= bottom) {
    for (int j = right; j >= left; j--) {
        mat[bottom][j] = num++;
    }
    bottom--;
}
```

Current:

```text
top = 1
bottom = 2
left = 0
right = 1
```

Move:

```text
right → left
```

So:

```text
mat[2][1] = 6
mat[2][0] = 7
```

Matrix:

```text
1 2 3
0 0 4
7 6 5
```

Then:

```cpp
bottom--;
```

Now:

```text
bottom = 1
```

---

# Step 4️⃣ → Bottom to Top

```cpp
if (left <= right) {
    for (int i = bottom; i >= top; i--) {
        mat[i][left] = num++;
    }
    left++;
}
```

Current:

```text
top = 1
bottom = 1
left = 0
right = 1
```

Move upward:

```text
mat[1][0] = 8
```

Matrix:

```text
1 2 3
8 0 4
7 6 5
```

Then:

```cpp
left++;
```

Now:

```text
left = 1
```

---

# Next Inner Layer 🔄

Now boundaries are:

```text
top = 1
bottom = 1
left = 1
right = 1
```

Only one cell remains:

```text
1 2 3
8 [ ] 4
7 6 5
```

### Left → Right

```cpp
mat[1][1] = 9;
```

Final:

```text
1 2 3
8 9 4
7 6 5
```

Now:

```text
num = 10
```

and boundaries cross.

Loop stops.

---

# 🔥 Complete Dry Run

For:

```text
n = 3
```

| Step | Direction    | Number(s) | Matrix change |
| ---- | ------------ | --------- | ------------- |
| 1    | Left → Right | 1,2,3     | Top row       |
| 2    | Top → Bottom | 4,5       | Right column  |
| 3    | Right → Left | 6,7       | Bottom row    |
| 4    | Bottom → Top | 8         | Left column   |
| 5    | Left → Right | 9         | Center        |

Final:

```text
1 2 3
8 9 4
7 6 5
```

---

# Why `num++`?

```cpp
mat[top][j] = num++;
```

Suppose:

```text
num = 1
```

Then:

```cpp
mat[top][j] = num++;
```

means:

```text
mat[top][j] = 1
num = 2
```

Next:

```text
mat[top][j] = 2
num = 3
```

So numbers automatically become:

```text
1 → 2 → 3 → 4 → ... → n²
```

---

# Why `top++`, `right--`, `bottom--`, `left++`?

Because after traversing one boundary, **that boundary is already completed**.

### After top row:

```cpp
top++;
```

Don't visit it again.

### After right column:

```cpp
right--;
```

Don't visit it again.

### After bottom row:

```cpp
bottom--;
```

Don't visit it again.

### After left column:

```cpp
left++;
```

Don't visit it again.

Therefore the spiral moves toward the center.

---

# Why are `if` conditions needed? ⭐

These are important:

```cpp
if (top <= bottom)
```

and

```cpp
if (left <= right)
```

They prevent filling a row/column that has already been crossed.

For example, when only one row remains:

```text
1 2 3
8 9 4
7 6 5
```

we don't want to traverse the same row/column again.

So:

```cpp
if (top <= bottom)
```

checks whether a valid row still exists.

And:

```cpp
if (left <= right)
```

checks whether a valid column still exists.


---

# 🔑 Pattern Connection with LeetCode 54

You just solved:

### LeetCode 54 – Spiral Matrix

There:

```text
Matrix
  ↓
Read in spiral
  ↓
Answer
```

Here:

### LeetCode 59 – Spiral Matrix II

```text
Numbers 1...n²
       ↓
Fill in spiral
       ↓
Matrix
```

So **both use exactly the same boundary technique**.

| Problem | Operation                 |
| ------- | ------------------------- |
| LC 54   | Matrix → Spiral traversal |
| LC 59   | Spiral numbers → Matrix   |

---

# Complexity

There are `n²` cells and every cell is filled exactly once.

### Time Complexity

```text
O(n²)
```

### Space Complexity

```text
O(n²)
```

because the output matrix itself contains `n²` elements.

**Auxiliary space:** `O(1)`.

