# 📘 LeetCode 1314: Matrix Block Sum

## 🔗 Question Link


**Link:** [LeetCode 1314 - Matrix Block Sum](https://leetcode.com/problems/matrix-block-sum/?utm_source=chatgpt.com)

---

# 📝 Problem Summary

Given a matrix `mat` and an integer `k`, for every cell `(i, j)`, find the **sum of all elements inside a square block** centered at `(i, j)`.

The block boundaries are:

```text
Top    = i - k
Bottom = i + k
Left   = j - k
Right  = j + k
```

Only consider **valid matrix indices**.

---

#  Example

Input

```text
mat =
1 2 3
4 5 6
7 8 9

k = 1
```

Output

```text
12 21 16

27 45 33

24 39 28
```

---

## Pattern Used

```text
2D Prefix Sum
```

Whenever a problem asks:

* Rectangle Sum
* Square Sum
* Block Sum
* Region Sum

Think immediately of **2D Prefix Sum**.

---

# 💡 Intuition

For every cell,

1. Find its square block.
2. Instead of traversing the whole block again,
3. Use a **Prefix Matrix** to get the rectangle sum in **O(1)**.

---

# 📌 Prefix Matrix Meaning

```text
prefix[i][j]

=

Sum of rectangle

(0,0)

↓

(i-1,j-1)
```

Example

Original Matrix

```text
1 2 3
4 5 6
7 8 9
```

Prefix Matrix

```text
0   0   0   0

0   1   3   6

0   5  12  21

0  12  27  45
```

Meaning

```text
prefix[2][3]

=

1+2+3
4+5+6

=

21
```

---

# 📌 Prefix Build Formula

```cpp
prefix[i][j] =
mat[i-1][j-1]
+ prefix[i-1][j]
+ prefix[i][j-1]
- prefix[i-1][j-1];
```

### Why subtract?

Top-left area gets counted **twice**, so subtract it once.

---

# 📌 Rectangle Sum Formula

Suppose rectangle

```text
             (r1,c1)

        int r1 = max(0,i-k);
        int c1 = max(0,j-k);


               ↓

             (r2,c2)
        int r2 = min(m-1,i+k);
        int c2 = min(n-1,j+k);

```

Then

```cpp
sum =
prefix[r2+1][c2+1]
- prefix[r1][c2+1]
- prefix[r2+1][c1]
+ prefix[r1][c1];
```

This gives rectangle sum in **O(1)**.

---

#  Dry Run

Matrix

```text
1 2 3
4 5 6
7 8 9
```

k = 1


## Step 1 : Create Prefix Matrix

Code

```cpp
vector<vector<int>> prefix(m+1, vector<int>(n+1,0));
```

Initially

```text
      0  1  2  3
    ----------------
0 |   0  0  0  0
1 |   0  0  0  0
2 |   0  0  0  0
3 |   0  0  0  0
```


## Step 2 : Build Prefix Matrix

Formula

```cpp
prefix[i][j] =
mat[i-1][j-1]
+ prefix[i-1][j]
+ prefix[i][j-1]
- prefix[i-1][j-1];
```



### i=1 j=1

Current element

```text
1
```

Calculation

```text
1 +0+0-0

=1
```

Prefix

```text
0 0 0 0
0 1 0 0
0 0 0 0
0 0 0 0
```


### i=1 j=2

Current

```text
2
```

Calculation

```text
2
+0
+1
-0

=3
```

Prefix

```text
0 0 0 0
0 1 3 0
0 0 0 0
0 0 0 0
```


### i=1 j=3

```text
3

+0

+3

-0

=6
```

Prefix

```text
0 0 0 0
0 1 3 6
0 0 0 0
0 0 0 0
```



### i=2 j=1

Current

```text
4
```

Calculation

```text
4

+1

+0

-0

=5
```

Prefix

```text
0 0 0 0
0 1 3 6
0 5 0 0
0 0 0 0
```

### i=2 j=2

Current

```text
5
```

Calculation

```text
5

+3

+5

-1

=12
```

Prefix

```text
0 0 0 0
0 1 3 6
0 5 12 0
0 0 0 0
```



### i=2 j=3

```text
6

+6

+12

-3

=21
```

Prefix

```text
0 0 0 0
0 1 3 6
0 5 12 21
0 0 0 0
```


### i=3 j=1

```text
7

+5

+0

-0

=12
```

### i=3 j=2

```text
8

+12

+12

-5

=27
```

### i=3 j=3

```text
9

+21

+27

-12

=45
```

Final Prefix Matrix

```text
      0   1   2   3
    -------------------
0 |   0   0   0   0
1 |   0   1   3   6
2 |   0   5  12  21
3 |   0  12  27  45
```


## Step 3 : Build Answer Matrix

Initially

```text
ans

0 0 0
0 0 0
0 0 0
```


### Cell (0,0)

Boundary

```text
r1=0
c1=0

r2=1
c2=1
```

Rectangle

```text
1 2
4 5
```

Formula

```cpp
prefix[2][2]
-prefix[0][2]
-prefix[2][0]
+prefix[0][0]
```

Calculation

```text
12

-0

-0

+0

=12
```

Store

```text
12 0 0
0  0 0
0  0 0
```


### Cell (0,1)

Boundary

```text
r1=0

c1=0

r2=1

c2=2
```

Rectangle

```text
1 2 3
4 5 6
```

Formula

```text
prefix[2][3]

-prefix[0][3]

-prefix[2][0]

+prefix[0][0]
```

Calculation

```text
21

-0

-0

+0

=21
```

Store

```text
12 21 0
0  0  0
0  0  0
```


### Cell (0,2)

Boundary

```text
r1=0

c1=1

r2=1

c2=2
```

Rectangle

```text
2 3
5 6
```

Formula

```text
prefix[2][3]

-prefix[0][3]

-prefix[2][1]

+prefix[0][1]
```

Calculation

```text
21

-0

-5

+0

=16
```

Store

```text
12 21 16
0  0  0
0  0  0
```


### Cell (1,0)

Boundary

```text
r1=0
c1=0

r2=2
c2=1
```

Rectangle

```text
1 2
4 5
7 8
```

Formula

```text
prefix[3][2]

-prefix[0][2]

-prefix[3][0]

+prefix[0][0]
```

```text
27

-0

-0

+0

=27
```

Store

```text
12 21 16
27  0  0
0   0  0
```


### Cell (1,1)

Entire Matrix

Formula

```text
prefix[3][3]

-prefix[0][3]

-prefix[3][0]

+prefix[0][0]
```

```text
45

-0

-0

+0

=45
```

Store

```text
12 21 16
27 45  0
0  0   0
```


### Cell (1,2)

Rectangle

```text
2 3
5 6
8 9
```

Formula

```text
45

-0

-12

+0

=33
```

Store

```text
12 21 16
27 45 33
0  0  0
```

### Cell (2,0)

Rectangle

```text
4 5
7 8
```

Formula

```text
27

-5

-0

+0

=24
```

Store

```text
12 21 16
27 45 33
24  0  0
```


### Cell (2,1)

Rectangle

```text
4 5 6
7 8 9
```

Formula

```text
45

-6

-0

+0

=39
```

Store

```text
12 21 16
27 45 33
24 39  0
```


### Cell (2,2)

Rectangle

```text
5 6
8 9
```

Formula

```text
45

-12

-12

+7

=28
```

Store

```text
12 21 16
27 45 33
24 39 28
```


## Final Answer Matrix

```text
12 21 16

27 45 33

24 39 28
```

---

# 📌 Building Answer Matrix

For every cell

```text
Find Block Boundary

     ↓

r1 = max(0,i-k)

     ↓

c1 = max(0,j-k)

     ↓

r2 = min(m-1,i+k)

     ↓

c2 = min(n-1,j+k)

     ↓

Rectangle Sum using Prefix

    ↓

Store in ans[i][j]
```

---

# 🎯 Why Prefix Matrix Size is (m+1) × (n+1)?

## 📝 Why Extra Row & Column?

### ❌ Without Extra Row & Column

```text
prefix[0][0]

needs

prefix[-1][0]
prefix[0][-1]
prefix[-1][-1]
```

Invalid indices ❌

Need multiple `if-else` conditions.



### ✅ With Extra Row & Column

```text
Prefix Matrix

0  0  0  0
0  1  3  6
0  5 12 21
0 12 27 45
```

* First row and first column are `0`.
* No invalid indices.
* Same formula works for every cell.
* No extra `if-else` for boundaries.

###  One-Line

> **Extra row and column (filled with 0) avoid boundary issues and let us use one common prefix formula for all cells.**

---

# ⏱️ Time Complexity

### Build Prefix

```text
O(m × n)
```


### Build Answer Matrix

```text
O(m × n)
```

Each rectangle sum is found in **O(1)**.


## Overall

```text
O(m × n)
```

---

# 📦 Space Complexity

Prefix Matrix

```text
O(m × n)
```

Answer Matrix

```text
O(m × n)
```

Overall

```text
O(m × n)
```

---

# ⭐ Important Formulas

### Prefix Build

```cpp
prefix[i][j] =
mat[i-1][j-1]
+ prefix[i-1][j]
+ prefix[i][j-1]
- prefix[i-1][j-1];
```

### Rectangle Sum

```cpp
sum =
prefix[r2+1][c2+1]
- prefix[r1][c2+1]
- prefix[r2+1][c1]
+ prefix[r1][c1];
```

