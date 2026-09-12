# 📝 GFG – Print Diagonally

### GFG Link

[Print Matrix in Diagonal Pattern](https://www.geeksforgeeks.org/problems/print-diagonally4331/1)

### Problem Statement

Give a n * n square matrix mat[][], return all the elements of its anti-diagonals from top to bottom.


![alt text](image.png)

```cpp
i + j
```

belong to the **same diagonal**.

Unlike **LeetCode 498 – Diagonal Traverse**, here we **do not reverse alternate diagonals**.

---

# Example

Given:

```text
1  2  3
4  5  6
7  8  9
```

Diagonals are:

```text
Diagonal 0 → 1
Diagonal 1 → 2 4
Diagonal 2 → 3 5 7
Diagonal 3 → 6 8
Diagonal 4 → 9
```

So output:

```text
1 2 4 3 5 7 6 8 9
```

---

# Core Concept ⭐

The main observation is:

> **Elements on the same diagonal have the same `i + j`.**

For example:

```text
3 → (0,2)
5 → (1,1)
7 → (2,0)
```

Their values of `i + j`:

```text
0 + 2 = 2
1 + 1 = 2
2 + 0 = 2
```

Therefore they belong to the same diagonal:

```text
diagonals[2] = {3, 5, 7}
```

---

# Full Code

```cpp
class Solution {
public:
    vector<int> antiDiagonalPattern(vector<vector<int>> mat) {

        int n = mat.size();         // rows
        int m = mat[0].size();      // columns

        // Store elements according to diagonal number
        map<int, vector<int>> diagonals;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                diagonals[i + j].push_back(mat[i][j]);
            }
        }

        // Build result Simple Print kr dena h 
        vector<int> result;

        for (int d = 0; d < diagonals.size(); d++) {

            for (int j = 0; j < diagonals[d].size(); j++) {
                result.push_back(diagonals[d][j]);
            }
        }

        return result;
    }
};
```

---

# Step-by-Step Explanation

## 1. Find rows and columns

```cpp
int n = mat.size();
int m = mat[0].size();
```

For:

```text
1 2 3
4 5 6
7 8 9
```

we have:

```text
n = 3
m = 3
```

---

## 2. Create Map

```cpp
map<int, vector<int>> diagonals;
```

We use:

```text
key   → diagonal number
value → elements of that diagonal
```

For example:

```text
diagonals[0] → {1}
diagonals[1] → {2,4}
diagonals[2] → {3,5,7}
...
```

---

# 3. Store Elements

```cpp
diagonals[i + j].push_back(mat[i][j]);
```

This is the **most important line**.

For every element, calculate:

```text
diagonal number = row + column
```

### Matrix

```text
1  2  3
4  5  6
7  8  9
```

### Mapping

| Element | `(i,j)` | `i+j` | Diagonal |
| ------- | ------- | ----: | -------- |
| 1       | `(0,0)` |     0 | 0        |
| 2       | `(0,1)` |     1 | 1        |
| 3       | `(0,2)` |     2 | 2        |
| 4       | `(1,0)` |     1 | 1        |
| 5       | `(1,1)` |     2 | 2        |
| 6       | `(1,2)` |     3 | 3        |
| 7       | `(2,0)` |     2 | 2        |
| 8       | `(2,1)` |     3 | 3        |
| 9       | `(2,2)` |     4 | 4        |

So map becomes:

```text
0 → [1]
1 → [2, 4]
2 → [3, 5, 7]
3 → [6, 8]
4 → [9]
```

---

# 4. Build Result

```cpp
for (int d = 0; d < diagonals.size(); d++) {
    
    for (int j = 0; j < diagonals[d].size(); j++) {
        result.push_back(diagonals[d][j]);
    }
}
```

We simply visit:

```text
d = 0 → [1]
d = 1 → [2,4]
d = 2 → [3,5,7]
d = 3 → [6,8]
d = 4 → [9]
```

Therefore:

```text
result =
1 2 4 3 5 7 6 8 9
```

---

# 🔥 Difference from LeetCode 498

This is important because both questions look similar.

### GFG – Print Diagonally

```text
Diagonal 0 → normal
Diagonal 1 → normal
Diagonal 2 → normal
Diagonal 3 → normal
```

Output:

```text
1 2 4 3 5 7 6 8 9
```

### LeetCode 498 – Diagonal Traverse

Alternate directions:

```text
Diagonal 0 → reverse
Diagonal 1 → normal
Diagonal 2 → reverse
Diagonal 3 → normal
```

Output:

```text
1 2 4 7 5 3 6 8 9
```

### Easy way to remember ⭐

| Question                     | Pattern           |
| ---------------------------- | ----------------- |
| **GFG Print Diagonally**     | Same direction    |
| **LC 498 Diagonal Traverse** | Zig-Zag direction |

But the **core concept is same**:

```text
i + j = same diagonal
```

---

### Complexity

For an `n × m` matrix:

```text
Time  : O(n × m × log(n+m))
Space : O(n × m)
```

Because `map` insertion takes `O(log(n+m))` and we store all matrix elements.

**Important:** If we use `vector<vector<int>>` instead of `map`, we can achieve **O(n × m)** time.
