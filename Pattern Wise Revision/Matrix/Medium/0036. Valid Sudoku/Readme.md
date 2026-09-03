

# 📝 LeetCode 36 - Valid Sudoku

### Leetcode Link

[LeetCode 36 – Valid Sudoku](https://leetcode.com/problems/valid-sudoku/?utm_source=chatgpt.com)

### GFG Link

[GFG – Check if given Sudoku is valid](https://www.geeksforgeeks.org/problems/is-sudoku-valid4820/1)

---

# 📌 Problem Statement

Given a **9 × 9 Sudoku board**, check whether the board is valid.

A Sudoku is valid if:

1. Every **row** contains digits `1-9` without repetition.
2. Every **column** contains digits `1-9` without repetition.
3. Every **3 × 3 box** contains digits `1-9` without repetition.
4. `.` means an empty cell, so we ignore it.

⚠️ We only need to check whether the current board is **valid**. We don't need to solve the Sudoku.

---

# 🔥 Sudoku Structure

```text
        9 × 9 Board
┌─────────┬─────────┬─────────┐
│         │         │         │
│   Box   │   Box   │   Box   │
│         │         │         │
├─────────┼─────────┼─────────┤
│         │         │         │
│   Box   │   Box   │   Box   │
│         │         │         │
├─────────┼─────────┼─────────┤
│         │         │         │
│   Box   │   Box   │   Box   │
│         │         │         │
└─────────┴─────────┴─────────┘

   9 Rows × 9 Columns
```

We have to check:

```text
       Sudoku
          │
    ┌─────┼─────┐
    ↓     ↓     ↓
  Rows  Columns Boxes
```

If duplicate found anywhere → `false`.

Otherwise → `true`.

---

# ⭐ Core Concept

The main idea is:

> **Har number ko 3 places par unique hona chahiye: Row + Column + 3×3 Box.**

For example, if current cell is:

```text
board[i][j] = '5'
```

then check:

```text
Does 5 already exist in row i?
        ↓
Does 5 already exist in column j?
        ↓
Does 5 already exist in its 3×3 box?
```

If yes anywhere:

```cpp
return false;
```

---

# 🧠 Important Index Concept

### Row

```cpp
board[i][j]
```

Here `i` remains same:

```text
board[0][0]
board[0][1]
board[0][2]
...
board[0][8]
```

So:

```cpp
board[i][j]
```

means **row check**.

---

### Column

```cpp
board[j][i]
```

Here `i` remains same:

```text
board[0][0]
board[1][0]
board[2][0]
...
board[8][0]
```

So:

```cpp
board[j][i]
```

means **column check**.

### Golden Rule ⭐

```text
board[i][j] → Row
board[j][i] → Column
```

---

# 🥇 Approach 1: Using `set`

This is the **easiest and most readable approach**.

## Code

```cpp
class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {

        // Check rows and columns
        for(int i = 0; i < 9; i++){

            set<char> row;
            set<char> col;

            for(int j = 0; j < 9; j++){

                // Row Check
                if(board[i][j] != '.'){

                    if(row.count(board[i][j]))
                        return false;

                    row.insert(board[i][j]);
                }

                // Column Check
                if(board[j][i] != '.'){

                    if(col.count(board[j][i]))
                        return false;

                    col.insert(board[j][i]);
                }
            }
        }

        // Check 3 × 3 boxes
        for(int row = 0; row < 9; row += 3){
            for(int col = 0; col < 9; col += 3){

                set<char> box;

                for(int i = row; i < row + 3; i++){
                    for(int j = col; j < col + 3; j++){

                        if(board[i][j] == '.')
                            continue;

                        if(box.count(board[i][j]))
                            return false;

                        box.insert(board[i][j]);
                    }
                }
            }
        }

        return true;
    }
};
```

---

# 🔍 Approach 1 Explanation

## 1. Row Set

```cpp
set<char> row;
```

This stores the numbers already seen in the current row.

Example:

```text
Row = 5 3 . . 7 . . . .
```

Initially:

```text
row = {}
```

Read `5`:

```text
row = {5}
```

Read `3`:

```text
row = {3,5}
```

If another `5` comes:

```cpp
row.count('5')
```

returns `1`.

Therefore:

```cpp
return false;
```


## 2. `count()`

```cpp
row.count(board[i][j])
```

Means:

> "Kya ye number already set ke andar present hai?"

If present:

```text
count = 1
```

If absent:

```text
count = 0
```


## 3. `insert()`

```cpp
row.insert(board[i][j]);
```

Means:

> Current number ko set mein store kar do.



## 🔵 Column Check

```cpp
set<char> col;
```

For column:

```cpp
board[j][i]
```

Example for column `0`:

```text
board[0][0]
board[1][0]
board[2][0]
board[3][0]
...
board[8][0]
```

So we store these values in `col`.

⚠️ Important mistake from your earlier code:

You had:

```cpp
if(row.count(board[j][i]))
```

❌ Wrong.

It should be:

```cpp
if(col.count(board[j][i]))
```

and:

```cpp
col.insert(board[j][i]);
```


## 🟩 3 × 3 Box Check

This is the slightly tricky part.

We start every box from:

```text
(0,0)   (0,3)   (0,6)

(3,0)   (3,3)   (3,6)

(6,0)   (6,3)   (6,6)
```

That's why:

```cpp
for(int row = 0; row < 9; row += 3)
```

and:

```cpp
for(int col = 0; col < 9; col += 3)
```

---

## Box Diagram

```text
        col
       0   3   6
       ↓   ↓   ↓
row 0 → [A] [B] [C]
row 3 → [D] [E] [F]
row 6 → [G] [H] [I]
```

Each `[ ]` represents a `3 × 3` box.


### Example

For:

```cpp
row = 0
col = 0
```

we check:

```text
(0,0) (0,1) (0,2)
(1,0) (1,1) (1,2)
(2,0) (2,1) (2,2)
```

That's the first box.

Then:

```cpp
col += 3
```

we get:

```text
(0,3) → second box
```

---

# 🔥 Why `i < row + 3`?

Suppose:

```cpp
row = 3
```

We need:

```text
3
4
5
```

So:

```cpp
for(int i = row; i < row + 3; i++)
```

gives:

```text
i = 3
i = 4
i = 5
```

Similarly:

```cpp
for(int j = col; j < col + 3; j++)
```

checks 3 columns.

Together:

```text
3 × 3 = 9 cells
```

---

# 🧪 Detailed Dry Run

Suppose:

```text
5 3 . | . 7 . | . . .
6 . . | 1 9 5 | . . .
. 9 8 | . . . | . 6 .
------+-------+------
8 . . | . 6 . | . . 3
4 . . | 8 . 3 | . . 1
7 . . | . 2 . | . . 6
------+-------+------
. 6 . | . . . | 2 8 .
. . . | 4 1 9 | . . 5
. . . | . 8 . | . 7 9
```


## 🟢 Step 1:

## `i = 0`

```cpp
set<char> row;
set<char> col;
```

Initially:

```text
row = {}
col = {}
```

We are checking:

```text
row 0
column 0
```


##  `j = 0`

Cell:

```cpp
board[0][0]
```

Value:

```text
5
```

### Row check

```cpp
row.count('5')
```

`5` present nahi hai.

So:

```cpp
row.insert('5');
```

Now:

```text
row = {5}
```

### Column check

```cpp
board[0][0]
```

Again value `5`.

```cpp
col.count('5')
```

Not present.

Insert:

```text
col = {5}
```



##  `j = 1`

### Row

```cpp
board[0][1] = 3
```

`3` row mein nahi hai.

```text
row = {5,3}
```

### Column

```cpp
board[1][0] = 6
```

⚠️ Notice:

```cpp
board[j][i]
board[1][0]
```

So column 0 ka next element `6`.

```text
col = {5,6}
```


##  `j = 2`

### Row

```cpp
board[0][2] = '.'
```

`.` hai → ignore.

### Column

```cpp
board[2][0] = '.'
```

Ignore.


##  `j = 3`

### Row

```cpp
board[0][3] = '.'
```

Ignore.

### Column

```cpp
board[3][0] = 8
```

So:

```text
col = {5,6,8}
```


##  `j = 4`

### Row

```cpp
board[0][4] = 7
```

So:

```text
row = {5,3,7}
```

### Column

```cpp
board[4][0] = 4
```

So:

```text
col = {5,6,8,4}
```



##  `j = 5`

Row:

```text
board[0][5] = .
```

Ignore.

Column:

```text
board[5][0] = 7
```

So:

```text
col = {5,6,8,4,7}
```

---

### 🔥 First row complete

```text
5 3 . . 7 . . . .
```

Our set:

```text
row = {5,3,7}
```

No duplicate.


### 🔥 First column complete

```text
5
6
.
8
4
7
.
.
.
```

Our set:

```text
col = {5,6,8,4,7}
```

No duplicate.

So:

```cpp
return false;
```

**nahi hua** → continue.

---

## 🟢 Now `i = 1`

New sets are created:

```text
row = {}
col = {}
```

Why?

Because we need to check **row 1 and column 1 separately**.

Row 1:

```text
6 . . 1 9 5 . . .
```

Column 1:

```text
3
.
9
.
.
.
6
.
.
```

Again numbers are inserted one-by-one.

---

## 🟥 Duplicate Example

Suppose a row was:

```text
5 3 . . 7 . 5 . .
```

When second `5` comes:

```cpp
row.count('5')
```

returns:

```text
1
```

That means:

```text
5 already exists ❌
```

Therefore:

```cpp
return false;
```

Done.

---

## 🟦 Now 3×3 Box Dry Run

After rows and columns, we do:

```cpp
for(int row = 0; row < 9; row += 3)
```

First:

```text
row = 0
```

and:

```cpp
for(int col = 0; col < 9; col += 3)
```

First:

```text
col = 0
```

So we're checking:

```text
┌─────────┐
│ 5 3 .   │
│ 6 . .   │
│ . 9 8   │
└─────────┘
```

Create:

```cpp
set<char> box;
```

Initially:

```text
box = {}
```

Now:

```cpp
for(int i = row; i < row + 3; i++)
```

means:

```text
i = 0
i = 1
i = 2
```

And `j`:

```text
j = 0
j = 1
j = 2
```

So cells are checked:

```text
(0,0) → 5
(0,1) → 3
(0,2) → .
(1,0) → 6
(1,1) → .
(1,2) → .
(2,0) → .
(2,1) → 9
(2,2) → 8
```

Finally:

```text
box = {5,3,6,9,8}
```

No duplicate → valid.



No duplicate → valid.

---

# 2️⃣ Dry Run — Boolean Array Approach

Now same board, but this time we don't use `set`.

We have:

```cpp
bool rows[9][9] = {};
bool cols[9][9] = {};
bool boxes[9][9] = {};
```

Initially everything is:

```text
false
```

Think:

```text
false = number not used
true  = number already used
```

---

## 🟢 First Cell

```text
board[0][0] = '5'
```

First:

```cpp
int num = board[i][j] - '1';
```

So:

```text
'5' - '1' = 4
```

Therefore:

```text
num = 4
```

---

## Find Box

```cpp
int box = (i / 3) * 3 + (j / 3);
```

Here:

```text
i = 0
j = 0
```

So:

```text
box = (0/3)*3 + (0/3)
    = 0 + 0
    = 0
```

Thus `5` belongs to:

```text
box 0
```

---

## Check

```cpp
if(rows[i][num] ||
   cols[j][num] ||
   boxes[box][num])
```

becomes:

```cpp
if(rows[0][4] ||
   cols[0][4] ||
   boxes[0][4])
```

Everything is:

```text
false
```

So no duplicate.

Now mark:

```cpp
rows[0][4] = true;
cols[0][4] = true;
boxes[0][4] = true;
```

Meaning:

```text
Row 0 → 5 used ✅
Column 0 → 5 used ✅
Box 0 → 5 used ✅
```

---

# Second Cell

```text
board[0][1] = '3'
```

Convert:

```text
'3' - '1' = 2
```

So:

```text
num = 2
```

Box:

```text
(0/3)*3 + (1/3)
= 0 + 0
= 0
```

Check:

```text
rows[0][2] = false
cols[1][2] = false
boxes[0][2] = false
```

Everything okay.

Mark:

```text
rows[0][2] = true
cols[1][2] = true
boxes[0][2] = true
```

---

# Third Cell

```text
board[0][2] = '.'
```

So:

```cpp
if(board[i][j] == '.')
    continue;
```

We simply skip it.

---

#  Next Important Cell

```text
board[0][4] = '7'
```

Convert:

```text
'7' - '1' = 6
```

So:

```text
num = 6
```

Box:

```text
(0/3)*3 + (4/3)
= 0 + 1
= 1
```

Therefore `7` belongs to **box 1**.

Check:

```text
rows[0][6]   → false
cols[4][6]   → false
boxes[1][6]  → false
```

No duplicate.

Then:

```text
rows[0][6] = true
cols[4][6] = true
boxes[1][6] = true
```

---

# 🔥 How Duplicate Is Detected?

Suppose later we get another `5` in **same row**.

Again:

```text
num = 4
```

Now:

```cpp
rows[0][4]
```

is already:

```text
true
```

So:

```cpp
if(rows[0][4] || ...)
```

becomes:

```cpp
if(true || false || false)
```

Therefore:

```cpp
return false;
```

---

# 🧠 Most Important Difference

### Set approach

We ask:

```text
"Is 5 already inside the set?"
```

using:

```cpp
row.count(5)
```

---

### Boolean approach

We ask:

```text
"Is 5 already marked true?"
```

using:

```cpp
rows[i][4]
```

---


# ⚔️ Both Approaches Comparison

| Feature            | Set Approach | Boolean Array           |
| ------------------ | ------------ | ----------------------- |
| Easy to understand | ⭐⭐⭐⭐⭐        | ⭐⭐⭐                     |
| Code readability   | Very easy    | Medium                  |
| Time               | O(1)*        | O(1)*                   |
| Space              | O(1)*        | O(1)*                   |
| Practical speed    | Good         | **Better**              |
| Interview          | Good         | **Excellent**           |
| Main concept       | Set          | Frequency/visited array |

`*` Sudoku is fixed at `9 × 9`.

---

# ⏱️ Complexity

## Set Solution

There are only:

```text
9 × 9 = 81 cells
```

for rows/columns and 81 cells for boxes.

Since Sudoku size is fixed:

> **Time = O(1)**
> **Space = O(1)**

For a generalized `N × N` version using `set`:

> **Time = O(N² log N)**

---

## Boolean Array Solution

Every cell is processed once.

```text
81 cells
```

For each cell, we perform constant-time array access.

Therefore:

> **Time = O(1)** for fixed 9×9 Sudoku.

And arrays are fixed size:

> **Space = O(1)**

