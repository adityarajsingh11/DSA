# 📝 GFG - Matrix Boundary Traversal

### GFG Link

[Boundary Traversal of Matrix](https://www.geeksforgeeks.org/problems/boundary-traversal-of-matrix-1587115620/1)

---

# Problem Statement

Given a matrix, print/traverse only the **boundary elements** of the matrix in **clockwise order**.

Boundary means the elements present on the outer edge of the matrix.

### Example

```text
Input:

1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16
```

Boundary traversal:

```text
    1 → 2 → 3 → 4
    ↑           ↓
    9           8
    ↑           ↓
    5          12
    ↑           ↓
    13←14←15 ← 16

```

Output:

```text
[1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5]
```

---

# Core Concept

Matrix ki boundary ko **4 parts** mein divide karo:

```text
        TOP
      → → → → → →

LEFT              RIGHT
 ↑                  ↓
 ↑                  ↓

      ← ← ← ← ← ← ←
       BOTTOM
```

Traversal order:

```text
1. Top Row       → Left to Right
2. Right Column  → Top to Bottom
3. Bottom Row    → Right to Left
4. Left Column   → Bottom to Top
```

---

# Step 1: Top Row

```cpp
for (int j = 0; j < m; j++) {
    ans.push_back(matrix[0][j]);
}
```

Example:

```text
1   2   3   4
─────────────
```

Output:

```text
1 2 3 4
```

Top row already traverse ho gayi.

---

# Step 2: Right Column

```cpp
for (int i = 1; i < n; i++) {
    ans.push_back(matrix[i][m - 1]);
}
```

Notice:

```cpp
i = 1
```

se start kiya hai.

Why?

Because:

```text
matrix[0][m-1]
```

already top row mein include ho chuka hai.

Example:

```text
1  2  3  4
         ↓
5        8
         ↓
9       12
         ↓
13 14 15 16
```

Add:

```text
8, 12, 16
```

---

# Step 3: Bottom Row 

```cpp
if (n > 1) {
    for (int j = m - 2; j >= 0; j--) {
        ans.push_back(matrix[n - 1][j]);
    }
}
```

Bottom row ko **right → left** traverse karna hai.

Example:

```text
13  14  15  16
←   ←   ←
```

We start from:

```cpp
m - 2
```

not `m - 1`.

Why?

Because:

```text
matrix[n-1][m-1] = 16
```

already right column mein add ho chuka hai.

So add:

```text
15, 14, 13
```

---

# Step 4: Left Column

```cpp
if (m > 1) {
    for (int i = n - 2; i > 0; i--) {
        ans.push_back(matrix[i][0]);
    }
}
```

Left column ko:

```text
Bottom → Top
```

traverse karna hai.

Example:

```text
13
↑
9
↑
5
```

We start:

```cpp
i = n - 2
```

Why?

Because bottom-left:

```text
matrix[n-1][0] = 13
```

already bottom row mein add ho chuka hai.

And condition:

```cpp
i > 0
```

because top-left:

```text
matrix[0][0] = 1
```

already top row mein add ho chuka hai.

So add:

```text
9, 5
```

---

# Code

```cpp
class Solution {
public:
    vector<int> boundaryTraversal(vector<vector<int>>& matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        vector<int> ans;

        // Step 1: Top row
        for(int j = 0; j < m; j++) {
            ans.push_back(matrix[0][j]);
        }

        // Step 2: Right column
        for(int i = 1; i < n; i++) {
            ans.push_back(matrix[i][m - 1]);
        }

        // Step 3: Bottom row
        if(n > 1) {
            for(int j = m - 2; j >= 0; j--) {
                ans.push_back(matrix[n - 1][j]);
            }
        }

        // Step 4: Left column
        if(m > 1) {
            for(int i = n - 2; i > 0; i--) {
                ans.push_back(matrix[i][0]);
            }
        }

        return ans;
    }
};
```

---

# Dry Run

Consider:

```text
1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16
```

### Step 1 — Top

```text
1 → 2 → 3 → 4
```

```text
ans = [1,2,3,4]
```

### Step 2 — Right

```text
4
↓
8
↓
12
↓
16
```

`4` skip because already added.

```text
ans = [1,2,3,4,8,12,16]
```

### Step 3 — Bottom

```text
16 ← 15 ← 14 ← 13
```

`16` skip because already added.

```text
ans = [1,2,3,4,8,12,16,15,14,13]
```

### Step 4 — Left

```text
13
↑
9
↑
5
↑
1
```

`13` and `1` skip because already added.

```text
ans = [1,2,3,4,8,12,16,15,14,13,9,5]
```

### Final Answer

```text
[1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5]
```

---

# Why These Starting Points? 🧠

This is the **most important part** of this question.

| Part            | Starting point | Why?                         |
| --------------- | -------------- | ---------------------------- |
| Top row         | `j = 0`        | Nothing visited              |
| Right column    | `i = 1`        | Top-right already visited    |
| Bottom row      | `j = m-2`      | Bottom-right already visited |
| Left column     | `i = n-2`      | Bottom-left already visited  |
| Left column end | `i > 0`        | Top-left already visited     |

Think:

```text
        1 → 2 → 3 → 4
                      ↓
        5             8
        ↑             ↓
        9            12
        ↑             ↓
       13 ← 14 ← 15 ← 16
```

Each corner is already covered by the previous side, so **corners ko duplicate nahi karna hai**.

---

# Why `if(n > 1)` and `if(m > 1)`?

Consider a **single row**:

```text
1 2 3 4
```

Top row already contains everything.

If we also traverse bottom row, elements duplicate ho jayenge.

That's why:

```cpp
if(n > 1)
```

---

Similarly, for a **single column**:

```text
1
2
3
4
```

Top row and right column can already cover the elements.

So left column ko separately traverse karne ki need nahi.

```cpp
if(m > 1)
```

---

# Complexity

Every boundary element is visited only once.

```text
Time Complexity  = O(n + m)
```

Because boundary contains approximately:

```text
2n + 2m - 4
```

elements.

Extra space:

```text
O(1)
```

excluding the output array.

If output array is included:

```text
O(n + m)
```
