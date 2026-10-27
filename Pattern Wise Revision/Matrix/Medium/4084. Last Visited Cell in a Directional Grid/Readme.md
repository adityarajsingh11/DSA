# 📝 LeetCode 4084 - Last Visited Cell in a Directional Grid

### LeetCode Link

[4084. Last Visited Cell in a Directional Grid](https://leetcode.com/problems/last-visited-cell-in-a-directional-grid/)

### GFG Link

No exact equivalent identified.

---

# Problem Statement

You are given an `m × n` grid where each cell contains one of four characters:

* `'L'`: Move one cell left.
* `'R'`: Move one cell right.
* `'U'`: Move one cell up.
* `'D'`: Move one cell down.

You start at cell `(0, 0)`, which is considered visited.

At each step, move according to the direction in the current cell.

The process stops if the next move:

* Goes outside the grid, or
* Enters a cell that has already been visited.

Return the coordinates `[row, col]` of the last visited cell.

**Important:** The indices are 0-based.

## Example

**Input:**

```cpp
grid = {
    {'R', 'D'},
    {'U', 'L'}
};
```

**Output:**

```cpp
[1, 0]
```

**Explanation:**

The movement is:

```text
       col 0       col 1
     ┌──────────┬──────────┐
row 0│  (0,0)   │  (0,1)   │
     │    R ────→    D    │
     ├────↑─────┼────↓─────┤
row 1│  (1,0)   │  (1,1)   │
     │    U     │    L     │
     └──────────┴──────────┘
```

**Movement sequence:**

```text
(0,0) ──R──→ (0,1)
                 |
                 D
                 ↓
              (1,1)
                 |
                 L
                 ←
              (1,0)
                 |
                 U
                 ↑
              (0,0)  Already visited!
```

**Last visited cell:** `(1,0)`
**Output:** `[1, 0]`


The process stops at `(1,0)` because the next cell `(0,0)` has already been visited.

Therefore, the answer is `[1,0]`.

---

# Core Concept ⭐

We use **Simulation + Visited Matrix**.

Instead of traversing every cell in a fixed order, we follow the direction specified by the current cell.

### Direction Mapping

| Direction | Row Change | Column Change |
| --------- | ---------: | ------------: |
| `L`       |          0 |            -1 |
| `R`       |          0 |            +1 |
| `U`       |         -1 |             0 |
| `D`       |         +1 |             0 |

For example, if the current position is `(1,2)`:

* `L` → `(1,1)`
* `R` → `(1,3)`
* `U` → `(0,2)`
* `D` → `(2,2)`

**Remember:** In a matrix, moving up decreases the row index, while moving down increases it.

---

# C++ Solution

This is your corrected approach using a `for` loop and a `visited` matrix.

```cpp
class Solution {
public:
    vector<int> lastVisitedCell(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        int row = 0;
        int col = 0;

        vector<vector<bool>> visited(m, vector<bool>(n, false));
        visited[0][0] = true;

        for (int i = 0; i < m * n; i++) {
            int newRow = row;
            int newCol = col;

            if (grid[row][col] == 'L') {
                newCol--;
            }
            else if (grid[row][col] == 'R') {
                newCol++;
            }
            else if (grid[row][col] == 'U') {
                newRow--;
            }
            else if (grid[row][col] == 'D') {
                newRow++;
            }

            // Check grid boundaries
            if (newRow < 0 || newRow >= m ||
                newCol < 0 || newCol >= n) {
                break;
            }

            // Check whether the cell is already visited
            if (visited[newRow][newCol]) {
                break;
            }

            row = newRow;
            col = newCol;

            visited[row][col] = true;
        }

        return {row, col};
    }
};
```


---

# Code Explanation

### Initialize the grid dimensions

```cpp
int m = grid.size();
int n = grid[0].size();
```

* `m` stores the number of rows.
* `n` stores the number of columns.

### Start at `(0,0)`

```cpp
int row = 0;
int col = 0;
```

These variables store the current cell's coordinates.

Initially:

```text
row = 0
col = 0
```

### Create the visited matrix

```cpp
vector<vector<bool>> visited(m, vector<bool>(n, false));
visited[0][0] = true;
```

Initially, all cells are unvisited.

We mark `(0,0)` as visited because the problem says that we start there and it is already visited.

For a `2 × 2` grid:

```text
visited =

T  F
F  F
```

Here, `T` means visited and `F` means unvisited.

### Why use a `for` loop?

```cpp
for (int i = 0; i < m * n; i++)
```

A grid contains `m × n` cells.

Because the process stops when we reach a boundary or an already visited cell, we can perform at most `m × n - 1` successful moves.

Therefore, `m * n` iterations are sufficient. The `break` statement stops the loop when the movement cannot continue.

**Note:** The loop variable `i` only limits the number of iterations. It does not represent the current row or column.

### Calculate the next position

```cpp
int newRow = row;
int newCol = col;
```

We create temporary variables so that we can calculate the next position without changing the current position immediately.

For example:

```text
Current position = (0,0)
Direction = R

newRow = 0
newCol = 1
```

The current position changes only after validating the next position.

### Follow the direction

```cpp
if (grid[row][col] == 'L') {
    newCol--;
}
else if (grid[row][col] == 'R') {
    newCol++;
}
else if (grid[row][col] == 'U') {
    newRow--;
}
else if (grid[row][col] == 'D') {
    newRow++;
}
```

We check the character at the current cell and calculate the next coordinates.

### Check the grid boundaries

```cpp
if (newRow < 0 || newRow >= m ||
    newCol < 0 || newCol >= n) {
    break;
}
```

This checks whether the next position is outside the grid.

For example, if the grid has two rows and two columns:

```text
Valid row indices:    0, 1
Valid column indices: 0, 1
```

If the next position is `(0,2)`, it is outside the grid because column `2` is invalid.

The process stops, and the current position remains unchanged.

### Check whether the next cell was visited

```cpp
if (visited[newRow][newCol]) {
    break;
}
```

If the next cell is already visited, we must stop without entering it.

For example:

```text
(0,0) → (0,1) → (1,1) → (1,0)
  ↑                           |
  └───────────────────────────┘
```

If the next move returns to `(0,0)`, we stop at `(1,0)`.

### Update the current position

```cpp
row = newRow;
col = newCol;

visited[row][col] = true;
```

We update the current position only if the next cell is valid and has not been visited.

Then we mark that cell as visited.

### Return the answer

```cpp
return {row, col};
```

After the process stops, `row` and `col` contain the coordinates of the last visited cell.

---

# Dry Run

Consider:

```cpp
grid = {
    {'R', 'D'},
    {'U', 'L'}
};
```

Initially:

```text
row = 0
col = 0

visited:
T  F
F  F
```

### Iteration 1

Current cell: `(0,0)`

```cpp
grid[0][0] == 'R'
```

Move right:

```text
newRow = 0
newCol = 1
```

The cell is inside the grid and unvisited.

Update:

```text
row = 0
col = 1
```

Visited matrix:

```text
T  T
F  F
```

### Iteration 2

Current cell: `(0,1)`

```cpp
grid[0][1] == 'D'
```

Move down:

```text
newRow = 1
newCol = 1
```

The cell is inside the grid and unvisited.

Update:

```text
row = 1
col = 1
```

Visited matrix:

```text
T  T
F  T
```

### Iteration 3

Current cell: `(1,1)`

```cpp
grid[1][1] == 'L'
```

Move left:

```text
newRow = 1
newCol = 0
```

The cell is inside the grid and unvisited.

Update:

```text
row = 1
col = 0
```

Visited matrix:

```text
T  T
T  T
```

### Iteration 4

Current cell: `(1,0)`

```cpp
grid[1][0] == 'U'
```

Move up:

```text
newRow = 0
newCol = 0
```

Check:

```cpp
visited[0][0] == true
```

The cell has already been visited, so `break` executes.

We do not update `row` or `col`.

Final position:

```text
row = 1
col = 0
```

**Output:**

```cpp
[1, 0]
```

---

# Why do we need `newRow` and `newCol`?

Suppose the current position is `(1,0)` and the direction is `U`.

The next position is `(0,0)`, which is already visited.

If we immediately update:

```cpp
row--;
```

our current position would change to `(0,0)`, even though the move must not be made.

Using temporary variables prevents this problem:

```cpp
int newRow = row;
int newCol = col;
```

We update the actual position only after checking that the move is valid.

---

# Time and Space Complexity

Let `m` be the number of rows and `n` be the number of columns.

* **Time Complexity:** `O(m × n)` — at most `m × n` iterations, with constant work per iteration.
* **Space Complexity:** `O(m × n)` — the visited matrix stores information for every cell.

# Pattern Recognition

This problem uses the following concepts:

* **Simulation:** Follow the directions step by step.
* **Matrix Traversal:** Work with row and column coordinates.
* **Visited Matrix:** Prevent revisiting cells.
* **Boundary Checking:** Prevent moving outside the grid.
