# 📝 LeetCode 566 - Reshape the Matrix

### LeetCode Link

[566. Reshape the Matrix](https://leetcode.com/problems/reshape-the-matrix/)

---

# Problem Statement

Given a matrix `mat` of size `n × m`, reshape it into a new matrix of size `r × c`.

**Important:** Elements ka order same rehna chahiye. Sirf matrix ka shape change karna hai.

### Example

```text
Input:

mat =
[
    [1, 2],
    [3, 4]
]

r = 1
c = 4
```

Elements ko same order mein rakhenge:

```text
1 → 2 → 3 → 4
```

Output:

```text
[
    [1, 2, 3, 4]
]
```

---

# Core Concept ⭐

### Matrix Reshape = **Flatten order ko maintain karna**

Original:

```text
1  2
3  4
```

Imagine karo matrix ek single line hai:

```text
1 → 2 → 3 → 4
```

Ab isi sequence ko new dimensions mein fill kar do.

For:

```text
r = 4
c = 1
```

Output:

```text
1
2
3
4
```

So:

> **Read old matrix row-by-row → Fill new matrix row-by-row.**

---

# Step 1: Dimensions Find Karo

```cpp
int n = mat.size();
int m = mat[0].size();
```

Here:

```text
n = original rows
m = original columns
```

---

# Step 2: Size Check ⭐

Original matrix mein total elements:

```text
n × m
```

New matrix mein total elements:

```text
r × c
```

Reshape tabhi possible hai jab:

```text
n × m == r × c
```

Code:

```cpp
if(n * m != r * c)
    return mat;
```

### Example

```text
Original = 2 × 2 = 4 elements
New      = 1 × 4 = 4 elements
```

Possible ✅

But:

```text
Original = 2 × 2 = 4
New      = 2 × 3 = 6
```

Possible nahi ❌

So original matrix return kar do.

---

# Step 3: New Matrix Create Karo

```cpp
vector<vector<int>> ans(r, vector<int>(c));
```

This creates:

```text
r rows
c columns
```

For `r = 1, c = 4`:

```text
[ 0  0  0  0 ]
```

---

# Step 4: New Matrix ke Pointer

```cpp
int row = 0;
int col = 0;
```

Ye batayenge ki next element `ans` mein kaha insert karna hai.

```text
ans
 ↓
row = 0
col = 0

[ ?  ?  ?  ? ]
```

---

# Step 5: Original Matrix Traverse Karo

```cpp
for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
```

Ye original matrix ko row-by-row read karega.

```text
1  2
3  4

↓
1 → 2 → 3 → 4
```

---

# Step 6: Element Copy Karo

```cpp
ans[row][col] = mat[i][j];
```

Matlab:

```text
Old matrix ka element
        ↓
New matrix ke current position par
```

---

# Step 7: Column Increase Karo

```cpp
col++;
```

Example:

```text
ans:

1  ?  ?  ?
   ↑
 col = 1
```

Next element yaha jayega.

---

# Step 8: Row Change ⭐

Agar current row completely fill ho gayi:

```cpp
if(col == c){
    row++;
    col = 0;
}
```

For example:

```text
r = 2
c = 2

ans:

1  2
   ↑
row = 0
col = 2
```

`col == c` means:

```text
current row full
```

So:

```text
row++;
col = 0;
```

Now:

```text
1  2
3  ?
↑
row = 1
col = 0
```

Next element new row ke first column mein jayega.

---

# Code

```cpp
class Solution {
public:
    vector<vector<int>> matrixReshape(vector<vector<int>>& mat, int r, int c) {

        int n = mat.size();
        int m = mat[0].size();

        // Reshape possible nahi hai
        if(n * m != r * c)
            return mat;

        vector<vector<int>> ans(r, vector<int>(c));

        int row = 0;
        int col = 0;

        // Original matrix traverse
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                ans[row][col] = mat[i][j];

                col++;

                // Current row full
                if(col == c) {
                    row++;
                    col = 0;
                }
            }
        }

        return ans;
    }
};
```

---

# Dry Run ⭐

Given:

```text
mat =
[
    [1, 2],
    [3, 4]
]

r = 1
c = 4
```

### Initial

```text
Original:

1  2
3  4

New:

[0  0  0  0]

row = 0
col = 0
```

### Element `1`

```cpp
ans[0][0] = mat[0][0];
```

```text
[1  0  0  0]
 ↑
row = 0
col = 1
```

### Element `2`

```text
[1  2  0  0]
```

```text
row = 0
col = 2
```

### Element `3`

```text
[1  2  3  0]
```

```text
row = 0
col = 3
```

### Element `4`

```text
[1  2  3  4]
```

After:

```cpp
col++;
```

```text
col = 4
```

Since:

```text
col == c
4 == 4
```

So:

```cpp
row++;
col = 0;
```

Finally:

```text
row = 1
col = 0
```

Loop complete.

### Answer

```text
[
    [1, 2, 3, 4]
]
```

---

# Dry Run Table

| Original element | `ans[row][col]` | New Matrix     |
| ---------------- | --------------- | -------------- |
| `1`              | `ans[0][0]`     | `[1, 0, 0, 0]` |
| `2`              | `ans[0][1]`     | `[1, 2, 0, 0]` |
| `3`              | `ans[0][2]`     | `[1, 2, 3, 0]` |
| `4`              | `ans[0][3]`     | `[1, 2, 3, 4]` |

---

# Another Example

```text
mat =
[
 [1, 2, 3],
 [4, 5, 6]
]

r = 3
c = 2
```

Total elements:

```text
2 × 3 = 6
3 × 2 = 6
```

So reshape possible.

Sequence:

```text
1 → 2 → 3 → 4 → 5 → 6
```

Fill `3 × 2`:

```text
1  2
3  4
5  6
```

---

# Why `row++` and `col = 0`?

This is the most important part:

```cpp
if(col == c) {
    row++;
    col = 0;
}
```

Suppose new matrix has `c = 2`:

```text
1  2
```

2 columns fill ho gayi.

So next element ko:

```text
next row
+
first column
```

par jaana hai:

```text
1  2
3  ?
↑
new row
col = 0
```

That's why:

```cpp
row++;
col=0;
```

---

# Complexity

Suppose original matrix has `n × m` elements.

### Time

Har element exactly **once** process hota hai:

```text
Time = O(n × m)
```

### Space

New matrix create ho rahi hai:

```text
Space = O(r × c)
```
