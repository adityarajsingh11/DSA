# 📝 LeetCode 832 — Flipping an Image

### LeetCode Link

[832. Flipping an Image](https://leetcode.com/problems/flipping-an-image/)

---

# Problem Statement

Given a binary matrix `image`, perform **two operations on every row**:

1. **Flip the row horizontally** → reverse the row.
2. **Invert every element**:

   * `0 → 1`
   * `1 → 0`

Return the modified image.

### Example

Original:

```text
1  1  0
1  0  1
0  0  0
```

### Step 1 — Reverse every row

```text
0  1  1
1  0  1
0  0  0
```

### Step 2 — Invert `0 ↔ 1`

```text
1  0  0
0  1  0
1  1  1
```

Final answer:

```text
1 0 0
0 1 0
1 1 1
```

---

# Core Concept ⭐

The question has **two operations**:

```text
Flip + Invert
```

### Flip

```text
1  0  0  1
↓
1  0  0  1
```

Example:

```text
1 0 1 0
```

becomes:

```text
0 1 0 1
```

This is simply **reverse each row**.

### Invert

```text
0 → 1
1 → 0
```

So the overall pattern is:

```text
For every row
      ↓
Reverse row
      ↓
Invert every element
```

---

# Full Code

```cpp
class Solution {
public:
    vector<vector<int>> flipAndInvertImage(vector<vector<int>>& image) {

        int row = image.size();
        int col = image[0].size();

        for(int i = 0; i < row; i++) {

            // Step 1: Reverse each row
            int start = 0;
            int end = col - 1;

            while(start < end) {

                swap(image[i][start], image[i][end]);

                start++;
                end--;
            }

            // Step 2: Invert each element
            for(int j = 0; j < col; j++) {

                if(image[i][j] == 0)
                    image[i][j] = 1;
                else
                    image[i][j] = 0;
            }
        }

        return image;
    }
};
```

---

# 🔄 Dry Run

Suppose:

```text
image =
1  1  0
1  0  1
0  0  0
```

Here:

```text
row = 3
col = 3
```

---

## `i = 0`

Current row:

```text
1  1  0
```

### Step 1 — Reverse

```text
1  1  0
↓
0  1  1
```

### Step 2 — Invert

```text
0 → 1
1 → 0
1 → 0
```

Row becomes:

```text
1  0  0
```

---

## `i = 1`

Current:

```text
1  0  1
```

### Reverse

```text
1  0  1
```

Same because it is symmetric.

### Invert

```text
1  0  1
↓
0  1  0
```

Row becomes:

```text
0  1  0
```

---

## `i = 2`

Current:

```text
0  0  0
```

### Reverse

```text
0  0  0
```

### Invert

```text
1  1  1
```

---

## Final Matrix

```text
1  0  0
0  1  0
1  1  1
```

---

# ⭐ Why `row` and `col`?

```cpp
int row = image.size();
int col = image[0].size();
```

For:

```text
1 2 3
4 5 6
```

we have:

```text
row = 2
col = 3
```

So:

```cpp
image[i][j]
```

means:

```text
i → row
j → column
```

---

# 🔍 Understanding the Reverse Part

You are using the same **two-pointer pattern** that we used in matrix rotation:

```cpp
int start = 0;
int end = col - 1;

while(start < end) {
    swap(image[i][start], image[i][end]);

    start++;
    end--;
}
```

For:

```text
1  0  0  1  1
```

Pointers:

```text
↑           ↑
start       end
```

Swap:

```text
1  0  0  1  1
↑           ↑
```

Then:

```text
1  0  0  1  1
   ↑     ↑
```

Continue until:

```text
start >= end
```

This reverses the row **in-place**.

---

# 🧠 Important Observation

Because values are only `0` and `1`, inversion can also be written as:

```cpp
image[i][j] = 1 - image[i][j];
```

Because:

```text
1 - 0 = 1
1 - 1 = 0
```

So your code:

```cpp
if(image[i][j] == 0)
    image[i][j] = 1;
else
    image[i][j] = 0;
```

can be shortened to:

```cpp
image[i][j] = 1 - image[i][j];
```

But **your current code is perfectly correct and beginner-friendly**.

---

# 🔥 Pattern Recognition

This question combines two patterns we already learned:

### Pattern 1 — Reverse Array

```cpp
start = 0;
end = n - 1;

while(start < end) {
    swap(arr[start], arr[end]);
    start++;
    end--;
}
```

### Pattern 2 — Matrix Traversal

```cpp
for(int i = 0; i < row; i++) {
    for(int j = 0; j < col; j++) {
        // process matrix[i][j]
    }
}
```

So:

```text
LeetCode 832
      ↓
Reverse each row
      +
Invert each element
```
---

# Complexity

There are `row × col` elements.

```text
Time  : O(row × col)
Space : O(1)
```

Because the matrix is modified **in-place** and no extra matrix is created.
