# 📝 LeetCode 1914 - Cyclically Rotating a Grid

### LeetCode Link

[1914. Cyclically Rotating a Grid](https://leetcode.com/problems/cyclically-rotating-a-grid/)

### GFG Link

[Rotate matrix element in Clockwise](https://www.geeksforgeeks.org/problems/rotate-matrix-elements-clockwise2336/1)

#### Note: `In this GFG Question Rotaion is clockwise with k = 1.Only Differnence in Rotation Logic `

---

# Problem Statement

You are given an `n × m` matrix `grid` and an integer `k`.

The matrix contains **layers/rings**.

You have to rotate **every layer `k` times in anti-clockwise direction**.

Each rotation moves every element of a layer by one position anti-clockwise.

---

# Example

Consider:

```text
grid =
1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16
```

There are **2 layers**:

```text
┌─────────────┐
│ 1  2  3  4  │  ← Layer 0
│ 5          8│
│ 9         12│
│13 14 15 16  │
└─────────────┘

    ┌───────┐
    │ 6  7  │  ← Layer 1
    │10 11  │
    └───────┘
```

For `k = 1`, every ring moves **one position anti-clockwise**.

---

# Core Concept 

The easiest way to solve this problem is:

```text
Matrix
  ↓
Extract one layer
  ↓
Store layer in 1D vector
  ↓
Rotate vector
  ↓
Put vector back into matrix
```

So:

```text
2D Layer → 1D Array → Rotation → 2D Layer
```

This is the main trick.

---

# ⭐ Step 1: Find Number of Layers

For an `n × m` matrix:

```cpp
int layers = min(n, m) / 2;
```

### Why?

Each layer needs at least **2 rows and 2 columns**.

Example:

```text
4 × 4
```

```text
min(4,4)/2 = 2
```

So there are:

```text
Layer 0
Layer 1
```

For:

```text
5 × 6
```

```text
min(5,6)/2 = 2
```

So:

```text
Layer 0
Layer 1
```

---

# ⭐ Step 2: Identify Boundaries

For each layer:

```cpp
int top = layer;
int left = layer;

int bottom = n - 1 - layer;
int right = m - 1 - layer;
```

For the outer layer:

```text
layer = 0
```

we get:

```text
top = 0
left = 0
bottom = n-1
right = m-1
```

For the next layer:

```text
layer = 1
```

we move one step inside:

```text
top = 1
left = 1
bottom = n-2
right = m-2
```

---

# ⭐ Step 3: Extract One Layer

We store the layer into:

```cpp
vector<int> vals;
```

We extract in **anti-clockwise traversal order**.

The four sides are:

```text
1. Top row
2. Right column
3. Bottom row
4. Left column
```

Code:

```cpp
for (int j = left; j <= right; j++)
    vals.push_back(grid[top][j]);

for (int i = top + 1; i <= bottom; i++)
    vals.push_back(grid[i][right]);

for (int j = right - 1; j >= left; j--)
    vals.push_back(grid[bottom][j]);

for (int i = bottom - 1; i > top; i--)
    vals.push_back(grid[i][left]);
```

---

# 🔍 Example of Extraction

Consider:

```text
1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16
```

Outer layer is extracted as:

```text
1 → 2 → 3 → 4
              ↓
              8
              ↓
              12
              ↓
              16
              ↓
13 ← 14 ← 15
↑
9
↑
5
```

So:

```text
vals =
[1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5]
```

Notice the traversal is around the ring.

---

# ⭐ Step 4: Effective Rotation

Suppose the layer contains:

```text
vals.size() = 12
```

and:

```text
k = 14
```

Rotating 14 times is equivalent to rotating:

```text
14 % 12 = 2
```

times.

Therefore:

```cpp
int rot = k % len;
```

### Why `%`?

Because after one complete cycle, the layer returns to its original position.

```text
12 rotations → original
13 rotations → same as 1
14 rotations → same as 2
```

So:

```text
Effective rotation = k % layer_length
```

---

# ⭐ Step 5: Rotate the Layer

Your code:

```cpp
vector<int> rotated(len);

for (int i = 0; i < len; i++) {
    rotated[i] = vals[(i + rot) % len];
}
```

This is the most important line:

```cpp
rotated[i] = vals[(i + rot) % len];
```

It means we take elements from `vals` starting after `rot` positions.

---

### Note: `for clockwise Direction:`

```cpp
rotated[(i + rot) % len] = vals[i];
```

---

# 🔍 Rotation Example

Suppose:

```text
vals = [1, 2, 3, 4, 5, 6]
k = 2
```

Then:

```text
rot = 2
```

We create:

```text
rotated[0] = vals[(0+2)%6] = vals[2] = 3
rotated[1] = vals[(1+2)%6] = vals[3] = 4
rotated[2] = vals[(2+2)%6] = vals[4] = 5
rotated[3] = vals[(3+2)%6] = vals[5] = 6
rotated[4] = vals[(4+2)%6] = vals[0] = 1
rotated[5] = vals[(5+2)%6] = vals[1] = 2
```

Therefore:

```text
vals:
1 2 3 4 5 6

rotated:
3 4 5 6 1 2
```

This represents an **anti-clockwise shift** according to the chosen extraction order.

---

# ⭐ Step 6: Put the Rotated Layer Back

After rotating the vector, we put it back into exactly the same traversal positions.

```cpp
int idx = 0;
```

Then:

### Top row

```cpp
for (int j = left; j <= right; j++)
    grid[top][j] = rotated[idx++];
```

### Right column

```cpp
for (int i = top + 1; i <= bottom; i++)
    grid[i][right] = rotated[idx++];
```

### Bottom row

```cpp
for (int j = right - 1; j >= left; j--)
    grid[bottom][j] = rotated[idx++];
```

### Left column

```cpp
for (int i = bottom - 1; i > top; i--)
    grid[i][left] = rotated[idx++];
```

The same order used for extraction is used for insertion.

---

# 💻 Code

```cpp
class Solution {
public:
    vector<vector<int>> rotateGrid(vector<vector<int>>& grid, int k) {

        int n = grid.size();
        int m = grid[0].size();

        int layers = min(n, m) / 2;

        for (int layer = 0; layer < layers; layer++) {

            vector<int> vals;

            int top = layer;
            int left = layer;
            int bottom = n - 1 - layer;
            int right = m - 1 - layer;

            // Step 1: Extract layer

            // Top row
            for (int j = left; j <= right; j++)
                vals.push_back(grid[top][j]);

            // Right column
            for (int i = top + 1; i <= bottom; i++)
                vals.push_back(grid[i][right]);

            // Bottom row
            for (int j = right - 1; j >= left; j--)
                vals.push_back(grid[bottom][j]);

            // Left column
            for (int i = bottom - 1; i > top; i--)
                vals.push_back(grid[i][left]);


            // Step 2: Rotate layer

            int len = vals.size();
            int rot = k % len;

            vector<int> rotated(len);

            for (int i = 0; i < len; i++) {
                rotated[i] = vals[(i + rot) % len];
            }


            // Step 3: Put layer back

            int idx = 0;

            // Top row
            for (int j = left; j <= right; j++)
                grid[top][j] = rotated[idx++];

            // Right column
            for (int i = top + 1; i <= bottom; i++)
                grid[i][right] = rotated[idx++];

            // Bottom row
            for (int j = right - 1; j >= left; j--)
                grid[bottom][j] = rotated[idx++];

            // Left column
            for (int i = bottom - 1; i > top; i--)
                grid[i][left] = rotated[idx++];
        }

        return grid;
    }
};
```

---

# 🔄 Complete Dry Run

Consider:

```text
grid =
1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16

k = 1
```

There are:

```text
layers = min(4,4)/2
       = 2
```

---

## Layer 0

Boundaries:

```text
top = 0
left = 0
bottom = 3
right = 3
```

Extract:

```text
vals =
[1,2,3,4,8,12,16,15,14,13,9,5]
```

Length:

```text
len = 12
```

Rotation:

```text
rot = k % len
    = 1 % 12
    = 1
```

New vector After Rotation of vals:

```text
[2,3,4,8,12,16,15,14,13,9,5,1]
```

Put it back:

```text
2   3   4   8
5   6   7  12
9  10  11  16
1  13  14  15
```

---

## Layer 1

Now:

```text
top = 1
left = 1
bottom = 2
right = 2
```

Inner layer:

```text
6  7
10 11
```

Extract:

```text
vals = [6,7,11,10]
```

Rotate by 1:

```text
[7,11,10,6]
```

Put back:

```text
2   3   4   8
5   7  11  12
9   6  10  16
1  13  14  15
```

Final matrix:

```text
2   3   4   8
5   7  11  12
9   6  10  16
1  13  14  15
```

---

# ⭐ Why `top + 1`?

Look at the right column.

The top-right corner has **already been added** while processing the top row.

Therefore we start from:

```cpp
top + 1
```

instead of:

```cpp
top
```

Otherwise the corner would be duplicated.

Same idea for the other sides.

---

# ⭐ Why `right - 1` for Bottom?

The bottom-right corner was already added while processing the right column.

Therefore:

```cpp
for(int j = right - 1; ...)
```

prevents duplicate corner.

---

# ⭐ Why `bottom - 1` for Left?

The bottom-left corner was already added while processing the bottom row.

Therefore:

```cpp
for(int i = bottom - 1; ...)
```

prevents duplicate corner.

---

# Important Boundary Pattern

For extracting a layer:

```text
        LEFT → RIGHT
       ┌────────────┐
       │            ↓
       │            RIGHT
       │            ↓
       │←───────────┘
       ↑
       LEFT
```

Code pattern:

```cpp
// Top
for(j = left; j <= right; j++)

// Right
for(i = top + 1; i <= bottom; i++)

// Bottom
for(j = right - 1; j >= left; j--)

// Left
for(i = bottom - 1; i > top; i--)
```

Remember this pattern.

---

# 🧠 Why We Use a Temporary Vector?

We could try to move elements directly inside the matrix, but that becomes complicated because moving one element can overwrite another element that we still need.

Instead:

```text
Matrix Layer
     ↓
  vector
     ↓
 rotate
     ↓
  vector
     ↓
Matrix Layer
```

This makes the problem much easier.


---

# Complexity Analysis

Let the matrix contain `n × m` elements.

Every matrix element belongs to some layer and is processed a constant number of times.

### Time Complexity

```text
O(n × m)
```

Even though we have an outer loop for layers, the total number of elements across all layers is `O(n*m)`.

### Space Complexity

For each layer we create vectors:

```cpp
vals
rotated
```

The largest layer contains `O(n*m)` elements in the worst case.

Therefore:

```text
O(n × m)
```

extra space.


---
---
---


### Therefore, remember this:

| Formula                              | 1D movement | Matrix rotation    |
| ------------------------------------ | ----------- | ------------------ |
| `rotated[(i + rot) % len] = vals[i]` | Right shift | **Clockwise**      |
| `rotated[i] = vals[(i + rot) % len]` | Left shift  | **Anti-clockwise** |
