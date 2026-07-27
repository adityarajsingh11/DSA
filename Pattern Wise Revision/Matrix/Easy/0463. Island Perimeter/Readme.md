# 📝 LeetCode 463 – Island Perimeter

**Problem Link:**
[LeetCode 463 – Island Perimeter](https://leetcode.com/problems/island-perimeter/?utm_source=chatgpt.com)

---

# 📌 Problem Summary

You are given a 2D grid.

* `1` → Land 🌳
* `0` → Water 🌊

There is exactly one island.

Find the **perimeter** (boundary length) of the island.

---

# Example

Input

```text
grid =

0 1 0 0
1 1 1 0
0 1 0 0
1 1 0 0
```

Output

```text
16
```

---

# 💡 Main Observation

Every land cell has **4 sides**.

```text
      Top
       |
  Left 1 Right
       |
     Bottom
```

If one side touches

* Water (`0`) ✅
* Outside Grid ✅  // boundary

Then that side contributes **1** to the perimeter.

---

# Intuition

Instead of finding the whole island,

Think about **one land cell at a time**.

For every land cell,

Ask four questions:

* Is the top exposed?
* Is the bottom exposed?
* Is the left exposed?
* Is the right exposed?

Every exposed side adds **1**.

---

# Example 1

Single Cell

```text
1
```

All four sides are exposed.

```text
Top

Left    Right

Bottom
```

Perimeter

```text
4
```

---

# Example 2

Two Connected Cells

```text
1 1
```

Initially

```text
4 + 4 = 8
```

But one side is shared.

```text
8 - 2 = 6
```

Actual perimeter

```text
6
```

---

# Example 3

```text
1
1
```

Again

```text
4 + 4 = 8

Shared side = 2

Answer = 6
```

---

# Approach

Traverse every cell.

If

```cpp
grid[i][j]==1
```

Check all four directions.

If neighbour is

* outside grid
* water

Increase perimeter.

---

# Why Check Four Directions?

Suppose

```text
1
```

Top

```text
No cell
```

Means

```text
Boundary

Perimeter++
```



Suppose

```text
1 0
```

Right side

```text
Water
```

Again

```text
Perimeter++
```



Suppose

```text
1 1
```

Right side

```text
Land
```

Shared edge.

Do NOT count.

---

# Algorithm

```text
Traverse every cell

↓

If current cell is land

↓

Check Top

↓

Check Bottom

↓

Check Left

↓

Check Right

↓

If neighbour is Water

OR

Outside Grid

↓

Perimeter++
```

---

# Dry Run

Input

```text
1 1
```


## Cell (0,0)

Top

```text
Outside

+1
```

Bottom

```text
Outside

+1
```

Left

```text
Outside

+1
```

Right

```text
Land

+0
```

Contribution

```text
3
```


## Cell (0,1)

Top

```text
Outside

+1
```

Bottom

```text
Outside

+1
```

Left

```text
Land

+0
```

Right

```text
Outside

+1
```

Contribution

```text
3
```

Total

```text
3+3=6
```

Correct.

---

# Why `||` (OR)?

Example

```text
1
```

Top

There are two possibilities.

### Case 1

Outside grid

```cpp
i==0
```

Boundary exists.


### Case 2

Inside grid but water

```cpp
grid[i-1][j]==0
```

Again boundary exists.

Either case means

```text
Perimeter++
```

Hence

```cpp
||
```

is used.

---

# Complexity

Time

```text
O(m × n)
```

We visit every cell once.


Space

```text
O(1)
```

Only one variable (`perimeter`) is used.
