# 📝 LeetCode 289 - Game of Life

### LeetCode Link

[289. Game of Life](https://leetcode.com/problems/game-of-life/)

### GFG Link

[Conway's Game Of Life](https://www.geeksforgeeks.org/dsa/program-for-conways-game-of-life/)

---

# Problem Statement

You are given a 2D board containing:

```text
1 → Live cell
0 → Dead cell
```

For **every cell**, we count its **8 neighboring cells**.

The next state is decided using these rules:

### Rule 1 — Live cell with fewer than 2 live neighbors

It dies.

```text
Live + < 2 neighbors → Dead
```

This is called **underpopulation**.


### Rule 2 — Live cell with 2 or 3 live neighbors

It survives.

```text
Live + 2 or 3 neighbors → Live
```


### Rule 3 — Live cell with more than 3 live neighbors

It dies.

```text
Live + > 3 neighbors → Dead
```

This is called **overpopulation**.

### Rule 4 — Dead cell with exactly 3 live neighbors

It becomes alive.

```text
Dead + 3 neighbors → Live
```

---

# Example

Input:

```text id="zj2qbg"
0 1 0
0 0 1
1 1 1
```

For each cell, we count its surrounding neighbors.

The important point is:

> **All cells must change simultaneously.**

This creates the main challenge of the problem.

---

# Core Concept

The biggest problem is:

### ❓ How can we update the board while still knowing the OLD state?

Suppose:

```text id="v6l5sa"
1 1
1 0
```

If we immediately change a `1` to `0`, then a neighboring cell may see that `0` and incorrectly think that the cell was originally dead.

Therefore:

```text id="2aqz9d"
OLD STATE
   ↓
Calculate neighbors
   ↓
Mark NEW STATE
   ↓
Finally convert everything
```

We use special temporary values:

```text id="t3l7rh"
1  → Live originally, remains live
0  → Dead originally, remains dead

-1 → Live originally, will become dead
 2 → Dead originally, will become live
```

This is the **in-place state encoding technique**.

---

# ⭐ State Encoding

This is the most important concept in your solution.

| Value | Meaning                        |
| ----- | ------------------------------ |
| `0`   | Originally dead → remains dead |
| `1`   | Originally live → remains live |
| `-1`  | Originally live → becomes dead |
| `2`   | Originally dead → becomes live |

Why do we need `-1` and `2`?

Because we need to store **both old and new information**.

### `-1`

```text
Originally:
1 = LIVE

Next state:
0 = DEAD
```

So:

```text
1 → -1
```

means:

> **Was live, but will become dead.**

### `2`

```text
Originally:
0 = DEAD

Next state:
1 = LIVE
```

So:

```text
0 → 2
```

means:

> **Was dead, but will become live.**

---

# ⭐ Why `-1` and `2` Are Useful?

Suppose:

```text id="g6os8m"
1  1  0
```

If the first `1` dies, we cannot directly write:

```text id="k9n3pk"
0
```

because another cell may still need to know:

```text
"This cell was originally LIVE."
```

Instead we write:

```text id="z7y4l5"
-1
```

Then when counting neighbors:

```cpp id="9n7x7q"
board[x][y] == 1 || board[x][y] == -1
```

both are considered **originally alive**.

---

# ⭐ Neighbor Directions

Every cell has at most **8 neighbors**.

```text id="jzv0qs"
↖  ↑  ↗
←  X  →
↙  ↓  ↘
```

For cell `(i,j)`:

```text id="m1oyx3"
(i-1,j-1)   (i-1,j)   (i-1,j+1)

(i,  j-1)     (i,j)   (i,  j+1)

(i+1,j-1)   (i+1,j)   (i+1,j+1)
```

We store these 8 directions using:

```cpp id="4klxpu"
vector<int> dx = {0,0,1,1,1,-1,-1,-1};
vector<int> dy = {1,-1,1,0,-1,1,0,-1};
```

Each `dx[k]` and `dy[k]` forms one direction.

---

# Direction Table

| `dx` | `dy` | Direction  |
| ---: | ---: | ---------- |
|  `0` |  `1` | Right      |
|  `0` | `-1` | Left       |
|  `1` |  `1` | Down-right |
|  `1` |  `0` | Down       |
|  `1` | `-1` | Down-left  |
| `-1` |  `1` | Up-right   |
| `-1` |  `0` | Up         |
| `-1` | `-1` | Up-left    |

For every direction:

```cpp id="0g3n0s"
int x = i + dx[k];
int y = j + dy[k];
```

So `(x,y)` becomes the neighboring cell.

---

# ⭐ Boundary Checking

Some neighbors may be outside the board.

For example, for:

```text id="y7k1y0"
0  1  0
1  1  0
```

the top-left cell doesn't have an upper-left neighbor.

So we check:

```cpp id="7j4c5s"
if(x >= 0 && x < n && y >= 0 && y < m)
```

Meaning:

```text id="o5kzqf"
x >= 0       → not above board
x < n        → not below board
y >= 0       → not left of board
y < m        → not right of board
```

Only valid neighbors are counted.

---

# ⭐ Counting Live Neighbors

Your code:

```cpp id="kq5vni"
if (x >= 0 && x < n && y >= 0 && y < m &&
    (board[x][y] == 1 || board[x][y] == -1)) {
    liveNeighbors++;
}
```

Why:

```cpp
board[x][y] == 1
```

means:

> Originally live and still live.

And:

```cpp
board[x][y] == -1
```

means:

> Originally live but marked to die.

Therefore both must count as **live neighbors from the old generation**.

We deliberately do **not** count `2` because:

```text
2 = originally dead → will become live
```

It was dead in the old generation.

---

# ⭐ Applying the Rules

## Rule 1 + Rule 3

For a live cell:

```cpp id="5wppq7"
if (board[i][j] == 1 &&
    (liveNeighbors < 2 || liveNeighbors > 3)) {
    
    board[i][j] = -1;
}
```

Meaning:

```text id="gghk2p"
LIVE
 ↓
neighbors < 2 OR neighbors > 3
 ↓
DEAD
```

We use `-1` instead of `0`.


## Rule 2

If live cell has:

```text id="u4b4i0"
2 or 3 live neighbors
```

we don't need to do anything.

It remains:

```text id="n9awj6"
1
```

---

## Rule 4

For a dead cell:

```cpp id="7a9m2k"
if (board[i][j] == 0 && liveNeighbors == 3) {
    board[i][j] = 2;
}
```

Meaning:

```text id="r9mt7e"
DEAD
 ↓
exactly 3 live neighbors
 ↓
LIVE
```

Again, we don't immediately write `1`.

We write:

```text id="m2j7lh"
2
```

because the original state was `0`.

---

# Full Code

```cpp id="0b3t1x"
class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {

        int n = board.size();
        int m = board[0].size();

        // 8 neighbor directions
        vector<int> dx = {0, 0, 1, 1, 1, -1, -1, -1};
        vector<int> dy = {1, -1, 1, 0, -1, 1, 0, -1};

        // Step 1: Calculate next state
        for(int i = 0; i < n; i++) {

            for(int j = 0; j < m; j++) {

                int liveNeighbors = 0;

                // Check 8 neighbors
                for(int k = 0; k < 8; k++) {

                    int x = i + dx[k];
                    int y = j + dy[k];

                    if(x >= 0 && x < n &&
                       y >= 0 && y < m &&
                       (board[x][y] == 1 ||
                        board[x][y] == -1)) {

                        liveNeighbors++;
                    }
                }

                // Live cell dies
                if(board[i][j] == 1 &&
                   (liveNeighbors < 2 ||
                    liveNeighbors > 3)) {

                    board[i][j] = -1;
                }

                // Dead cell becomes live
                if(board[i][j] == 0 &&
                   liveNeighbors == 3) {

                    board[i][j] = 2;
                }
            }
        }

        // Step 2: Convert temporary states
        for(int i = 0; i < n; i++) {

            for(int j = 0; j < m; j++) {

                if(board[i][j] == -1)
                    board[i][j] = 0;

                else if(board[i][j] == 2)
                    board[i][j] = 1;
            }
        }
    }
};
```

---

# 🔍 Dry Run of State Encoding

Consider:

```text id="glf4xb"
0 1 0
0 0 1
1 1 1
```

Suppose after processing some cells, a live cell needs to die.

Instead of:

```text id="iy9l4w"
1 → 0
```

we do:

```text id="3otx2x"
1 → -1
```

So temporarily the board may look like:

```text id="hcx8vj"
0  -1  0
0   0  1
1   1  1
```

When another cell checks its neighbors, it sees:

```cpp id="j4jcyx"
board[x][y] == -1
```

and knows:

> This cell was originally alive.

So it counts it.

At the end:

```text id="w3i3n9"
-1 → 0
 2 → 1
```

and the final board contains only:

```text id="5js2ko"
0 and 1
```

---

# ⭐ Very Important: Why We Check `board[i][j] == 1`

Notice:

```cpp id="1f0v9m"
if(board[i][j] == 1 && ...)
```

We only process the cell as **originally live** if it is still `1`.

Why don't we use:

```cpp
board[i][j] == 1 || board[i][j] == -1
```

for the current cell?

Because `-1` means:

> This cell was already processed and has already been marked as dying.

So we don't want to process it again.

---

# 🧠 Complete Flow

Remember the entire algorithm like this:

```text id="g7d7fw"
             Board
               ↓
       Pick one cell
               ↓
       Check 8 neighbors
               ↓
   Count ORIGINAL live cells
               ↓
       Apply Game of Life
          rules
          ↓
    ┌───────────────┐
    │               │
 Live dies       Dead lives
    ↓               ↓
   -1                2
    │               │
    └───────┬───────┘
            ↓
       Process all cells
            ↓
       Final conversion
            ↓
        -1 → 0
         2 → 1
```

---

# ⭐ Why Is This an In-Place Solution?

Normally, we could create another matrix:

```cpp id="h5l9h1"
vector<vector<int>> next = board;
```

and calculate the next generation there.

That would require:

```text id="jgn9e6"
O(n × m)
```

extra space.

But LeetCode asks for an **in-place update**.

So we use:

```text id="g5s3nr"
-1 and 2
```

to store temporary state information inside the original board.

Therefore:

```text id="c0d3wq"
No second matrix
      ↓
O(1) auxiliary space
```

---

# Alternative: Extra Matrix

The easier-to-understand approach would be:

```text id="3db6vh"
original board → calculate → new board
```

But:

```text id="c4x9gv"
Space = O(n*m)
```

Your solution is better because it performs the update **in-place**.

---


# Complexity

Let the board have:

```text id="q0o2z1"
n × m
```

cells.

For every cell we check exactly 8 neighbors.

Therefore:

```text id="j5m6xw"
Time = O(n × m)
```

The final conversion is also:

```text id="m8r3a8"
O(n × m)
```

Overall:

### Time Complexity

```text id="x6s6s4"
O(n × m)
```

### Space Complexity

```text id="g3k4e6"
O(1)
```

The `dx` and `dy` arrays contain only 8 elements, so they are constant space.
