# 📝 LeetCode 766 - Toeplitz Matrix

### LeetCode Link

[766. Toeplitz Matrix](https://leetcode.com/problems/toeplitz-matrix/)

### GFG Link

[Toeplitz Matrix](https://www.geeksforgeeks.org/problems/toeplitz-matrix/1)

---

# Problem Statement

Given a matrix, check whether it is a **Toeplitz Matrix** or not.

A matrix is called a **Toeplitz Matrix** if **every diagonal from top-left to bottom-right contains the same element**.

### Example 1

```text
1  2  3  4
5  1  2  3
9  5  1  2
```

Check the diagonals:

```text
1 → 1 → 1

2 → 2 → 2

3 → 3

5 → 5

9
```

Every diagonal has the same value.

Therefore:

```text
true
```

---

# Example 2

```text
1  2  3
5  1  2
9  5  8
```

Look at this diagonal:

```text
3
   ↓
   2
      ↓
      8
```

We have:

```text
3 != 2
```

So it is **not** a Toeplitz matrix.

Answer:

```text
false
```

---

# Core Concept ⭐

The key observation is:

> In a Toeplitz matrix, every element must be equal to the element immediately **down-right** from it.

So for every cell:

```text
matrix[i][j]
```

we compare it with:

```text
matrix[i+1][j+1]
```

Diagram:

```text
matrix[i][j] ─────→
     ↘
       matrix[i+1][j+1]
```

If:

```text
matrix[i][j] != matrix[i+1][j+1]
```

then immediately:

```text
return false;
```

If all such pairs are equal:

```text
return true;
```

---

# Why `i < n-1` and `j < m-1`?

Your code:

```cpp
for(int i = 0; i < n-1; i++){
    for(int j = 0; j < m-1; j++){
```

We compare:

```cpp
matrix[i][j]
```

with:

```cpp
matrix[i+1][j+1]
```

Therefore, `i+1` and `j+1` must be valid indices.

For example, if:

```text
n = 3
```

valid rows are:

```text
0, 1, 2
```

We cannot allow:

```text
i = 2
```

because:

```text
i + 1 = 3
```

which is outside the matrix.

Therefore:

```cpp
i < n - 1
j < m - 1
```

---

# Full Code

```cpp
class Solution {
public:
    bool isToeplitzMatrix(vector<vector<int>>& matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        for(int i = 0; i < n - 1; i++) {

            for(int j = 0; j < m - 1; j++) {

                if(matrix[i][j] != matrix[i + 1][j + 1])
                    return false;
            }
        }

        return true;
    }
};
```

---

# 🔍 Detailed Dry Run

Consider:

```text
1  2  3  4
5  1  2  3
9  5  1  2
```

Here:

```text
n = 3
m = 4
```

### `i = 0`

#### `j = 0`

Compare:

```text
matrix[0][0] = 1
matrix[1][1] = 1
```

```text
1 == 1 ✅
```

#### `j = 1`

```text
matrix[0][1] = 2
matrix[1][2] = 2
```

```text
2 == 2 ✅
```

#### `j = 2`

```text
matrix[0][2] = 3
matrix[1][3] = 3
```

```text
3 == 3 ✅
```

---

### `i = 1`

#### `j = 0`

```text
matrix[1][0] = 5
matrix[2][1] = 5
```

```text
5 == 5 ✅
```

#### `j = 1`

```text
matrix[1][1] = 1
matrix[2][2] = 1
```

```text
1 == 1 ✅
```

#### `j = 2`

```text
matrix[1][2] = 2
matrix[2][3] = 2
```

```text
2 == 2 ✅
```

All comparisons passed.

Therefore:

```cpp
return true;
```

---

# 🧠 Visual Understanding

For:

```text
1  2  3  4
5  1  2  3
9  5  1  2
```

The important comparisons are:

```text
1  2  3  4
   ↘  ↘  ↘
5  1  2  3
   ↘  ↘  ↘
9  5  1  2
```

Every down-right pair should be equal:

```text
1 = 1 = 1
2 = 2 = 2
3 = 3
5 = 5
```

That's exactly what the nested loops check.

---

# ⭐ Why We Don't Need to Traverse Complete Diagonals

A common approach might be:

```text
Start from every diagonal
      ↓
Traverse entire diagonal
      ↓
Check all elements
```

But that's unnecessary.

If every cell equals its **down-right neighbor**, then automatically the entire diagonal is equal.

For example:

```text
1 → 1 → 1 → 1
```

Checking:

```text
1 == 1
1 == 1
1 == 1
```

is enough.

So instead of explicitly traversing diagonals, we simply check:

```cpp
matrix[i][j] == matrix[i+1][j+1]
```

This makes the solution very simple.

---


# Complexity

For an `n × m` matrix:

### Time Complexity

```text
O(n × m)
```

Every relevant cell is checked once.

### Space Complexity

```text
O(1)
```

No extra data structure is used.
