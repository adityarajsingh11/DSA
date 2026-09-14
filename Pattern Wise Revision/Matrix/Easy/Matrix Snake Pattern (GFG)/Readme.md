# 📝 GFG - Matrix Snake Pattern

### GFG Link

[Snake Pattern](https://www.geeksforgeeks.org/problems/print-matrix-in-snake-pattern-1587115621/1)

---

# Problem Statement

Given a matrix, print its elements in a **snake pattern**.

In snake pattern:

* **Even-indexed rows** → left to right
* **Odd-indexed rows** → right to left

### Example

```text
Input:

1   2   3
4   5   6
7   8   9
```

Snake traversal:

```text
    1 → 2 → 3
            ↓
    6 ← 5 ← 4
    ↓
    7 → 8 → 9
```

Output:

```text
[1, 2, 3, 6, 5, 4, 7, 8, 9]
```

---

# Core Concept 

Normal matrix traversal:

```text
→ → →
→ → →
→ → →
```

Snake traversal:

```text
→ → →
← ← ←
→ → →
← ← ←
```

So the **direction changes after every row**.

The easiest way to decide direction:

```cpp
if(i % 2 == 0)
```

### Even row

```text
i = 0, 2, 4, ...
```

Traverse:

```text
Left → Right
```

### Odd row

```text
i = 1, 3, 5, ...
```

Traverse:

```text
Right → Left
```

---

# Step-by-Step Approach

## Step 1: Traverse rows

```cpp
for(int i = 0; i < n; i++)
```

We process one complete row at a time.

---

## Step 2: Check row number

```cpp
if(i % 2 == 0)
```

If row number is even:

```text
Left → Right
```

Otherwise:

```text
Right → Left
```

---

# Even Row

```cpp
for(int j = 0; j < n; j++) {
    ans.push_back(matrix[i][j]);
}
```

For:

```text
1  2  3
```

we get:

```text
1 → 2 → 3
```

---

# Odd Row

```cpp
for(int j = n - 1; j >= 0; j--) {
    ans.push_back(matrix[i][j]);
}
```

For:

```text
4  5  6
```

we get:

```text
6 → 5 → 4
```

---

# Code

```cpp
class Solution {
public:
    vector<int> snakePattern(vector<vector<int>> matrix) {

        int n = matrix.size();
        vector<int> ans;

        for(int i = 0; i < n; i++) {

            // Even row → left to right
            if(i % 2 == 0) {

                for(int j = 0; j < n; j++) {
                    ans.push_back(matrix[i][j]);
                }
            }

            // Odd row → right to left
            else {

                for(int j = n - 1; j >= 0; j--) {
                    ans.push_back(matrix[i][j]);
                }
            }
        }

        return ans;
    }
};
```

---

# Dry Run 

Given:

```text
matrix =
[
 [1, 2, 3],
 [4, 5, 6],
 [7, 8, 9]
]
```

### Row 0

```text
i = 0
```

```text
0 % 2 == 0
```

So:

```text
Left → Right
```

```text
1 → 2 → 3
```

```text
ans = [1, 2, 3]
```

---

### Row 1

```text
i = 1
```

```text
1 % 2 != 0
```

So:

```text
Right → Left
```

```text
6 → 5 → 4
```

```text
ans = [1, 2, 3, 6, 5, 4]
```

---

### Row 2

```text
i = 2
```

```text
2 % 2 == 0
```

So:

```text
Left → Right
```

```text
7 → 8 → 9
```

Final:

```text
ans = [1, 2, 3, 6, 5, 4, 7, 8, 9]
```

---

# Dry Run Table

| Row `i` | `i % 2` | Direction    | Elements |
| ------: | ------: | ------------ | -------- |
|       0 |       0 | Left → Right | `1 2 3`  |
|       1 |       1 | Right → Left | `6 5 4`  |
|       2 |       0 | Left → Right | `7 8 9`  |

Final:

```text
[1, 2, 3, 6, 5, 4, 7, 8, 9]
```

---

# Why `i % 2`? 🧠

`%` gives the remainder.

```text
0 % 2 = 0  → Even
1 % 2 = 1  → Odd
2 % 2 = 0  → Even
3 % 2 = 1  → Odd
```

Therefore:

```text
i % 2 == 0
      ↓
Even row
      ↓
Left → Right
```

and

```text
i % 2 != 0
      ↓
Odd row
      ↓
Right → Left
```

This is the main trick of the problem.

---

# Complexity

For an `n × n` matrix, every element is visited exactly once.

```text
Time Complexity = O(n²)
```

The answer array stores all `n²` elements:

```text
Output Space = O(n²)
```

Apart from the output:

```text
Auxiliary Space = O(1)
```
