# 📝 LeetCode 240 — Search a 2D Matrix II

#### Leetode link
[240. Search a 2D Matrix II](https://leetcode.com/problems/search-a-2d-matrix-ii/)

#### GFG Link
[Search in a Matrix](https://www.geeksforgeeks.org/problems/search-in-a-matrix17201720/1)




#### GFG Link

## Problem Statement

You are given an `m × n` matrix and an integer `target`. Return `true` if the target exists; otherwise, return `false`.

The matrix follows two conditions:

1. Each row is sorted in ascending order from left to right.
2. Each column is sorted in ascending order from top to bottom.

**Important:** Unlike LeetCode 74, the entire matrix is not necessarily sorted when read row by row.

### Example

```text
matrix = [
    [ 1,  4,  7, 11, 15],
    [ 2,  5,  8, 12, 19],
    [ 3,  6,  9, 16, 22],
    [10, 13, 14, 17, 24],
    [18, 21, 23, 26, 30]
]

target = 5
```

Output:

```text
true
```

Because `5` exists at position `{1, 1}`.

---

# Method 1: Binary Search on Each Row

## Core Concept

We apply binary search separately to each row.

However, we first check whether the target can exist in that row:

```cpp
if (matrix[i][0] <= target &&
    target <= matrix[i][m - 1])
```

Here:

* `matrix[i][0]` is the first element of the row.
* `matrix[i][m - 1]` is the last element of the row.

If the target is outside this range, we skip that row.

If the target falls within the range, we apply binary search.

### C++ Code

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();

        for (int i = 0; i < n; i++) {

            if (matrix[i][0] <= target &&
                target <= matrix[i][m - 1]) {

                int start = 0;
                int end = m - 1;

                while (start <= end) {
                    int mid = start + (end - start) / 2;

                    if (matrix[i][mid] == target)
                        return true;

                    else if (matrix[i][mid] < target)
                        start = mid + 1;

                    else
                        end = mid - 1;
                }
            }
        }

        return false;
    }
};
```

## Dry Run

Consider:

```text
matrix = [
    [1, 4, 7, 11, 15],
    [2, 5, 8, 12, 19],
    [3, 6, 9, 16, 22]
]

target = 5
```

### Step 1: Check row 0

```text
[1, 4, 7, 11, 15]
```

Range check:

```text
1 <= 5 <= 15  → true
```

Apply binary search:

```text
start = 0
end = 4
mid = 2
matrix[0][2] = 7
```

Since `5 < 7`:

```cpp
end = mid - 1;  // 1
```

Next iteration:

```text
start = 0
end = 1
mid = 0
matrix[0][0] = 1
```

Since `5 > 1`:

```cpp
start = mid + 1;  // 1
```

Next iteration:

```text
start = 1
end = 1
mid = 1
matrix[0][1] = 4
```

Since `5 > 4`:

```cpp
start = mid + 1;  // 2
```

Now `start > end`, so binary search ends without finding `5`.

### Step 2: Check row 1

```text
[2, 5, 8, 12, 19]
```

Range check:

```text
2 <= 5 <= 19  → true
```

Apply binary search:

```text
start = 0
end = 4
mid = 2
matrix[1][2] = 8
```

Since `5 < 8`:

```cpp
end = mid - 1;  // 1
```

Next iteration:

```text
start = 0
end = 1
mid = 0
matrix[1][0] = 2
```

Since `5 > 2`:

```cpp
start = mid + 1;  // 1
```

Next iteration:

```text
start = 1
end = 1
mid = 1
matrix[1][1] = 5
```

Target found!

```cpp
return true;
```

**Output: `true`**

## Complexity Analysis

Let `n` be the number of rows and `m` the number of columns.

* **Time Complexity:** `O(n log m)` in the worst case.
* **Auxiliary Space:** `O(1)`.

---

# Method 2: Staircase Search

## Core Concept

Instead of searching every row separately, we use the fact that **both rows and columns are sorted**.

Start at the **top-right corner**.

For every current element, there are three possibilities:

1. If `matrix[i][j] == target`, return `true`.
2. If `matrix[i][j] > target`, move left.
3. If `matrix[i][j] < target`, move down.

### Why does this work?

Suppose the current element is at the top-right corner:

```text
[ 1,  4,  7, 11, 15]
[ 2,  5,  8, 12, 19]
[ 3,  6,  9, 16, 22]
[10, 13, 14, 17, 24]
[18, 21, 23, 26, 30]
```

The current element is `15`.

**Case 1: Current element > target**

Suppose the target is `5`.

```text
15 > 5
```

Everything below `15` in that column is at least `19`, so none of those elements can be `5`.

Therefore, eliminate the current column by moving left.

**Case 2: Current element < target**

Suppose the target is `20`.

```text
15 < 20
```

Every element to the left of `15` in the same row is smaller than `15`, so none can be `20`.

Therefore, eliminate the current row by moving down.

**This is the key idea:** Each comparison eliminates one entire row or column.

## C++ Code

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int n = matrix.size();
        int m = matrix[0].size();

        int i = 0;
        int j = m - 1;

        while (i < n && j >= 0) {

            if (matrix[i][j] == target)
                return true;

            else if (matrix[i][j] > target)
                j--;  // Move left

            else
                i++;  // Move down
        }

        return false;
    }
};
```

## Detailed Dry Run

Consider:

```text
matrix = [
    [ 1,  4,  7, 11, 15],
    [ 2,  5,  8, 12, 19],
    [ 3,  6,  9, 16, 22],
    [10, 13, 14, 17, 24],
    [18, 21, 23, 26, 30]
]

target = 5
```

### Step 1: Initialize pointers

```cpp
int i = 0;
int j = m - 1;
```

Since `m = 5`:

```text
i = 0
j = 4
```

We start at the top-right corner:

```text
[ 1,  4,  7, 11, (15)]
[ 2,  5,  8, 12,  19 ]
[ 3,  6,  9, 16,  22 ]
[10, 13, 14, 17,  24 ]
[18, 21, 23, 26,  30 ]
```

Current element:

```text
matrix[0][4] = 15
target = 5
```

Since:

```text
15 > 5
```

Execute:

```cpp
j--;
```

Now:

```text
i = 0
j = 3
```

We move left.

### Step 2: Check `11`

```text
[ 1,  4,  7, (11), 15]
[ 2,  5,  8,  12,  19]
[ 3,  6,  9,  16,  22]
[10, 13, 14,  17,  24]
[18, 21, 23,  26,  30]
```

Current element:

```text
matrix[0][3] = 11
```

Since:

```text
11 > 5
```

Execute:

```cpp
j--;
```

Now:

```text
i = 0
j = 2
```

### Step 3: Check `7`

```text
[ 1,  4, (7), 11, 15]
[ 2,  5,  8, 12, 19]
[ 3,  6,  9, 16, 22]
[10, 13, 14, 17, 24]
[18, 21, 23, 26, 30]
```

Current element:

```text
matrix[0][2] = 7
```

Since:

```text
7 > 5
```

Execute:

```cpp
j--;
```

Now:

```text
i = 0
j = 1
```

### Step 4: Check `4`

```text
[ 1, (4), 7, 11, 15]
[ 2,  5,  8, 12, 19]
[ 3,  6,  9, 16, 22]
[10, 13, 14, 17, 24]
[18, 21, 23, 26, 30]
```

Current element:

```text
matrix[0][1] = 4
```

Since:

```text
4 < 5
```

Execute:

```cpp
i++;
```

Why move down?

The current row is sorted, and every element to the left of `4` is smaller than `4`. Therefore, the target `5` cannot be anywhere to the left in this row.

Now:

```text
i = 1
j = 1
```

### Step 5: Check `5`

```text
[ 1,  4,  7, 11, 15]
[ 2, (5), 8, 12, 19]
[ 3,  6,  9, 16, 22]
[10, 13, 14, 17, 24]
[18, 21, 23, 26, 30]
```

Current element:

```text
matrix[1][1] = 5
```

Check:

```cpp
if (matrix[i][j] == target)
```

```text
5 == 5 → true
```

Therefore:

```cpp
return true;
```

**Output: `true`**

### Complete Dry Run Table

| Step | `i` | `j` | Current element | Comparison | Action       |
| ---: | --: | --: | --------------: | ---------- | ------------ |
|    1 |   0 |   4 |              15 | `15 > 5`   | Move left    |
|    2 |   0 |   3 |              11 | `11 > 5`   | Move left    |
|    3 |   0 |   2 |               7 | `7 > 5`    | Move left    |
|    4 |   0 |   1 |               4 | `4 < 5`    | Move down    |
|    5 |   1 |   1 |               5 | `5 == 5`   | Target found |

## Complexity Analysis

* **Time Complexity:** `O(n + m)`.
* **Auxiliary Space:** `O(1)`.

In the worst case, we move left at most `m` times and down at most `n` times.

---

# Which Approach Is Better?

| Feature                      | Binary Search on Each Row                | Staircase Search |
| ---------------------------- | ---------------------------------------- | ---------------- |
| Main technique               | Binary search                            | Two pointers     |
| Starting position            | First element of each row's search range | Top-right corner |
| Time Complexity              | `O(n log m)`                             | `O(n + m)`       |
| Auxiliary Space              | `O(1)`                                   | `O(1)`           |
| Uses row sorting             | Yes                                      | Yes              |
| Uses column sorting          | No                                       | Yes              |
| Best choice for LeetCode 240 | Good                                     | **Recommended**  |

### My recommendation

For **LeetCode 240, use Staircase Search**.

It uses both row and column ordering to eliminate an entire row or column at every step. Its time complexity is `O(n + m)`, which is better than `O(n log m)` asymptotically for large, similarly sized matrices.

---

# Why Didn't Staircase Search Work for LeetCode 74?

🔗 [LeetCode 74 — Search a 2D Matrix](https://leetcode.com/problems/search-a-2d-matrix/)

This is an important interview concept.

The two problems have **different matrix properties**.

## LeetCode 74

The matrix satisfies:

1. Every row is sorted.
2. The first element of each row is greater than the last element of the previous row.

Example:

```text
[
    [ 1,  3,  5,  7],
    [10, 11, 16, 20],
    [23, 30, 34, 60]
]
```

Notice:

```text
7 < 10
20 < 23
```

The entire matrix is sorted when read row by row.

However, **the columns are not necessarily sorted**.

For example, in the first column:

```text
1
10
23
```

This column happens to be sorted, but the problem's guarantee is about row order and the relationship between consecutive rows, not independent row/column sorting in general.

The matrix can be treated as a sorted 1D array, so binary search is the natural solution.

## LeetCode 240

The matrix satisfies:

1. Every row is sorted.
2. Every column is sorted.

Example:

```text
[
    [ 1,  4,  7, 11, 15],
    [ 2,  5,  8, 12, 19],
    [ 3,  6,  9, 16, 22],
    [10, 13, 14, 17, 24],
    [18, 21, 23, 26, 30]
]
```

Notice that the first column is sorted:

```text
1
2
3
10
18
```

And the first row is sorted:

```text
1, 4, 7, 11, 15
```

But the matrix is **not sorted row by row as one continuous array**, because:

```text
15 > 2
```

If we flatten it, the sequence would be:

```text
1, 4, 7, 11, 15, 2, 5, 8, 12, 19, ...
```

That sequence is not sorted.

Staircase search works here because it uses both row and column sorting.

## A Simple Way to Remember

| Problem                                                              | Matrix properties                         | Recommended approach              |
| -------------------------------------------------------------------- | ----------------------------------------- | --------------------------------- |
| [LeetCode 74](https://leetcode.com/problems/search-a-2d-matrix/)     | Rows sorted, and consecutive rows ordered | Binary search on virtual 1D array |
| [LeetCode 240](https://leetcode.com/problems/search-a-2d-matrix-ii/) | Every row and every column sorted         | Staircase search                  |

**Interview rule:**

* If the entire matrix is sorted row by row, use **binary search on a virtual 1D array**.
* If only rows and columns are individually sorted, use **staircase search**.


---
---
---


**LeetCode 74 mein columns automatically sorted hote hain.** Chalo mathematically samajhte hain.

### Given Conditions

1. Har row sorted hai.
2. Har row ka first element, previous row ke last element se bada hai.

Example:

```cpp
[
    [ 1,  3,  5,  7],
    [10, 11, 16, 20],
    [23, 30, 34, 60]
]
```

### Columns automatically sorted kyun hain?

Suppose hum kisi bhi column `j` ko consider karte hain.

Humein pata hai:

```text
Previous row ka last element < Next row ka first element
```

Mathematically:

```text
matrix[i][n-1] < matrix[i+1][0]
```

Aur kyunki har row sorted hai:

```text
matrix[i][j] <= matrix[i][n-1]
```

Similarly, next row sorted hai:

```text
matrix[i+1][0] <= matrix[i+1][j]
```

In teeno ko combine karne par:

```text
matrix[i][j]
    <= matrix[i][n-1]
    < matrix[i+1][0]
    <= matrix[i+1][j]
```

Therefore:

```text
matrix[i][j] < matrix[i+1][j]
```

**Hence, har column bhi strictly increasing hoga!** ✅

### Toh kya Staircase Search LeetCode 74 mein work karega?

**Haan!** Staircase Search LeetCode 74 mein bhi work karega, kyunki uski conditions rows aur columns dono ko sorted guarantee karti hain.

Lekin complexity compare karo:

| Approach                          | Time Complexity |
| --------------------------------- | --------------- |
| Binary Search on flattened matrix | `O(log(m × n))` |
| Staircase Search                  | `O(m + n)`      |

Yahan `m` = rows aur `n` = columns.

### Interview mein kya use karna chahiye?

* **LeetCode 74:** Flattened Binary Search — `O(log(m × n))`, jo faster hai.
* **LeetCode 240:** Staircase Search — `O(m + n)`, kyunki matrix ko flattened sorted array nahi maan sakte.

**Yaad rakhna:** LeetCode 74 mein staircase search invalid nahi hai. Bas flattened binary search zyada efficient hai. 💯
