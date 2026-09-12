# 📝 LeetCode 1424 – Diagonal Traverse II

### LeetCode Link

[1424. Diagonal Traverse II](https://leetcode.com/problems/diagonal-traverse-ii/)

### GFG Link

No exact GFG equivalent is needed here. The closest related problem is [Print Matrix in Diagonal Pattern](https://www.geeksforgeeks.org/problems/print-matrix-in-diagonal-pattern/1).

---

# Problem Statement

Given a **2D list of integers** `nums`, return all elements in **diagonal order**.

⚠️ Important difference:

Unlike a normal matrix, **each row can have a different number of elements**.

Example:

![alt text](image.png)

```text
nums =
[
    [1, 2, 3],
    [4, 5],
    [6, 7, 8, 9]
]
```

We need to traverse elements diagonally.

The answer is:

```text
[1, 4, 2, 6, 5, 3, 7, 8, 9]
```

---

# Core Concept ⭐

The main observation is still:

> **Elements having the same `i + j` belong to the same diagonal.**

For example:

```text
1  2  3
4  5
6  7  8  9
```

Coordinates:

```text
1 → (0,0) → i+j = 0

2 → (0,1) → i+j = 1
4 → (1,0) → i+j = 1

3 → (0,2) → i+j = 2
5 → (1,1) → i+j = 2
6 → (2,0) → i+j = 2
```

So:

```text
Diagonal 0 → [1]
Diagonal 1 → [2,4]
Diagonal 2 → [3,5,6]
...
```

---

# Full Code

```cpp
class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& nums) {

        map<int, vector<int>> diagonals;

        // Store elements according to i + j
        for (int i = 0; i < nums.size(); i++) {

            for (int j = 0; j < nums[i].size(); j++) {

                diagonals[i + j].push_back(nums[i][j]);
            }
        }

        vector<int> result;

        // Reverse each diagonal
        for (int d = 0; d < diagonals.size(); d++) {

            for (int j = diagonals[d].size() - 1; j >= 0; j--) {

                result.push_back(diagonals[d][j]);
            }
        }

        return result;
    }
};
```

---

# Step 1️⃣ – Store Elements by `i + j`

```cpp
diagonals[i + j].push_back(nums[i][j]);
```

This means:

```text
key   → diagonal number
value → elements belonging to that diagonal
```

For:

```text
1  2  3
4  5
6  7  8  9
```

Map becomes:

```text
0 → [1]
1 → [2,4]
2 → [3,5,6]
3 → [7]
4 → [8]
5 → [9]
```

---

# Step 2️⃣ – Reverse Each Diagonal

This is the important part:

```cpp
for(int j = diagonals[d].size() - 1; j >= 0; j--)
```

We traverse each diagonal **from back to front**.

For example:

```text
diagonal[1] = [2,4]
```

Reverse:

```text
4 → 2
```

Similarly:

```text
diagonal[2] = [3,5,6]
```

Reverse:

```text
6 → 5 → 3
```

So the result becomes:

```text
1 → 4 → 2 → 6 → 5 → 3 → ...
```

---

# Dry Run

Take:

```text
nums =
[
 [1,2,3],
 [4,5],
 [6,7,8,9]
]
```

### Grouping

| `i+j` | Elements  |
| ----: | --------- |
|     0 | `[1]`     |
|     1 | `[2,4]`   |
|     2 | `[3,5,6]` |
|     3 | `[7]`     |
|     4 | `[8]`     |
|     5 | `[9]`     |

### Reverse each

```text
d = 0 → [1]

d = 1 → [4,2]

d = 2 → [6,5,3]

d = 3 → [7]

d = 4 → [8]

d = 5 → [9]
```

Final:

```text
[1, 4, 2, 6, 5, 3, 7, 8, 9]
```

---

# Why `nums[i].size()`? ⭐

This is an important difference from normal matrix questions.

In a normal matrix:

```cpp
for(int j = 0; j < nums[0].size(); j++)
```

could work because every row has the same number of columns.

But here:

```text
Row 0 → 3 elements
Row 1 → 2 elements
Row 2 → 4 elements
```

Therefore we must write:

```cpp
for(int j = 0; j < nums[i].size(); j++)
```

because **every row can have a different size**.

---

# Difference Between Related Questions

This is a useful sequence to remember:

### GFG – Print Diagonally

```text
Same diagonal
   ↓
i + j
   ↓
Normal order
```

Example:

```text
1 2 4 3 5 6 ...
```

### LC 498 – Diagonal Traverse

```text
Same diagonal
   ↓
i + j
   ↓
Alternate direction
```

Example:

```text
1 2 4 7 5 3 ...
```

### LC 1424 – Diagonal Traverse II

```text
Jagged 2D array
   ↓
Same i + j
   ↓
Reverse each diagonal
```

Example:

```text
1 4 2 6 5 3 ...
```

---

### Complexity

Let `N` = total number of elements.

```text
Time  : O(N log N)
Space : O(N)
```

`O(N log N)` comes from using `map`. The elements themselves are stored in the map and result.

### Interview Trick

> **`i + j` identifies the diagonal; because LC 1424 wants the upper-right → lower-left order, reverse every stored diagonal.**
