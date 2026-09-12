# 📝 LeetCode 498 – Diagonal Traverse

### LeetCode Link

[498. Diagonal Traverse](https://leetcode.com/problems/diagonal-traverse/)

### GFG Link

[Print Matrix in Diagonal Pattern](https://www.geeksforgeeks.org/problems/print-matrix-in-diagonal-pattern/1)


---

# Problem Statement

Given a matrix, return all its elements in **diagonal order**.

The traversal happens diagonally and changes direction every time:

```text
↗  ↙  ↗  ↙  ↗ ...
```

### Example

Given:

```text
1  2  3
4  5  6
7  8  9
```

Diagonal groups are:

```text
Diagonal 0 → [1] --> eg. same i+j value
Diagonal 1 → [2, 4]
Diagonal 2 → [3, 5, 7]
Diagonal 3 → [6, 8]
Diagonal 4 → [9]
```

But the required **zig-zag order** is:

```text
1 → 2 → 4 → 7 → 5 → 3 → 6 → 8 → 9
```

---

# Core Concept ⭐

The most important observation is:

## Elements on the same diagonal have the same `i + j`

For example:

```text
1  2  3
4  5  6
7  8  9
```

For diagonal containing `3, 5, 7`:

```text
3 → (0,2)
5 → (1,1)
7 → (2,0)
```

Calculate:

```text
0 + 2 = 2
1 + 1 = 2
2 + 0 = 2
```

So all belong to:

```text
diagonal = i + j = 2
```

Therefore:

```cpp
diagonals[i + j].push_back(mat[i][j]);
```

is the key line.

---

# Full Code

```cpp
class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {

        int n = mat.size();
        int m = mat[0].size();

        // Store elements according to diagonal number
        map<int, vector<int>> diagonals;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                diagonals[i + j].push_back(mat[i][j]);
            }
        }

        vector<int> result;

        // Traverse diagonals in zig-zag order
        for (int d = 0; d < diagonals.size(); d++) {

            // Even diagonal → reverse
            for (int j = diagonals[d].size() - 1; j >= 0; j--) {
                if (d % 2 == 0) {
                    result.push_back(diagonals[d][j]);
                }
            }

            // Odd diagonal → normal
            if (d % 2 == 1) {
                for (int j = 0; j < diagonals[d].size(); j++) {
                    result.push_back(diagonals[d][j]);
                }
            }
        }

        return result;
    }
};
```

> Your original code is correct. Above code only separates the even/odd traversal a little more clearly.

---

# How `i + j` Creates Diagonals

Take:

```text
1  2  3
4  5  6
7  8  9
```

### Diagonal 0

```text
1 → (0,0)

i + j = 0 + 0 = 0
```

```text
diagonals[0] = [1]
```

### Diagonal 1

```text
2 → (0,1)
4 → (1,0)
```

Both:

```text
0 + 1 = 1
1 + 0 = 1
```

So:

```text
diagonals[1] = [2,4]
```

### Diagonal 2

```text
3 → (0,2)
5 → (1,1)
7 → (2,0)
```

All have:

```text
i + j = 2
```

So:

```text
diagonals[2] = [3,5,7]
```

Therefore:

```text
diagonals:

0 → [1]
1 → [2,4]
2 → [3,5,7]
3 → [6,8]
4 → [9]
```

---

# Why Zig-Zag / Reverse? ⭐

The problem doesn't simply want:

```text
1, 2, 4, 3, 5, 7, 6, 8, 9
```

It wants alternating directions.

### Even diagonal → Reverse

```text
diagonals[0] = [1]
```

Reverse:

```text
1
```

---

### Odd diagonal → Straight

```text
diagonals[1] = [2,4]
```

Straight:

```text
2 → 4
```

---

### Even diagonal → Reverse

```text
diagonals[2] = [3,5,7]
```

Reverse:

```text
7 → 5 → 3
```

---

### Odd diagonal → Straight

```text
diagonals[3] = [6,8]
```

```text
6 → 8
```

---

### Even diagonal → Reverse

```text
diagonals[4] = [9]
```

```text
9
```

So final:

```text
1 → 2 → 4 → 7 → 5 → 3 → 6 → 8 → 9
```

---

# Dry Run

For:

```text
mat =
1 2 3
4 5 6
7 8 9
```

After grouping:

| Diagonal | Stored elements | Traversal |
| -------- | --------------- | --------- |
| 0        | `[1]`           | `1`       |
| 1        | `[2,4]`         | `2,4`     |
| 2        | `[3,5,7]`       | `7,5,3`   |
| 3        | `[6,8]`         | `6,8`     |
| 4        | `[9]`           | `9`       |

Result:

```text
[1, 2, 4, 7, 5, 3, 6, 8, 9]
```

---

# Important Code Logic

### Store by diagonal

```cpp
diagonals[i + j].push_back(mat[i][j]);
```

Think:

```text
same i+j → same diagonal
```

### Check direction

```cpp
if (d % 2 == 0)
```

means:

```text
Even diagonal → reverse
```

And:

```cpp
if (d % 2 == 1)
```

means:

```text
Odd diagonal → straight
```

---

### Interview Trick

> **Same `i + j` = same anti-diagonal. Alternate the direction of every diagonal to get the required zig-zag order.**

### Complexity

For an `n × m` matrix:

```text
Time  : O(n × m log(n+m))   // because map is used
Space : O(n × m)
```

If we use a `vector<vector<int>>` instead of `map`, grouping can be done in **O(n × m)** time.
