# 📝 LeetCode 54 — Spiral Matrix

### LeetCode Link

[54. Spiral Matrix](https://leetcode.com/problems/spiral-matrix/)

### GFG Link

[Spirally traversing a matrix](https://www.geeksforgeeks.org/problems/spirally-traversing-a-matrix-1587115621/1)

---

# Problem Statement

Given an `n × m` matrix, return all elements of the matrix in **spiral order**.

We have to traverse the matrix in this order:

```text
→ Right
↓ Down
← Left
↑ Up
```

Then repeat for the inner part of the matrix.

### Example

Given:

```text
1   2   3   4
5   6   7   8
9  10  11  12
13  14  15  16
```

Spiral traversal:

```text
1 → 2 → 3 → 4
            ↓
5 → 6 → 7   8
↑       ↓   ↓
9 10 ← 11  12
↑           ↓
13←14 ← 15←16
```

Answer:

```text
[1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5, 6, 7, 11, 10]
```

---

# Core Concept ⭐

The main idea is to maintain **4 boundaries**:

```cpp
int top = 0;
int bottom = n - 1;

int left = 0;
int right = m - 1;
```

Think of them as the current rectangle:

```text
        left          right
          ↓             ↓
       ┌──────────────────┐
 top → │                  │
       │                  │
       │     remaining    │
       │      matrix      │
       │                  │
bottom→│                  │
       └──────────────────┘
```

After traversing one side, we move that boundary inward.

```text
Top    → top++
Bottom → bottom--
Left   → left++
Right  → right--
```

---

# ⭐ Four Steps of Spiral Traversal

Every iteration follows exactly these 4 steps:

```text
1. Left → Right
2. Top → Bottom
3. Right → Left
4. Bottom → Top
```

Then the boundaries shrink and we repeat.

```text
        1 → 2 → 3 → 4
                    ↓
        5           8
        ↑           ↓
        9← 10 ← 11← 12
```

---

# Full Code

```cpp
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {

        vector<int> ans;

        int n = matrix.size();
        int m = matrix[0].size();

        int top = 0;
        int bottom = n - 1;

        int left = 0;
        int right = m - 1;

        while(top <= bottom && left <= right) {

            // Step 1: Left → Right
            for(int j = left; j <= right; j++) {
                ans.push_back(matrix[top][j]);
            }
            top++;

            // Step 2: Top → Bottom
            for(int i = top; i <= bottom; i++) {
                ans.push_back(matrix[i][right]);
            }
            right--;

            // Step 3: Right → Left
            if(top <= bottom) {
                for(int j = right; j >= left; j--) {
                    ans.push_back(matrix[bottom][j]);
                }
                bottom--;
            }

            // Step 4: Bottom → Top
            if(left <= right) {
                for(int i = bottom; i >= top; i--) {
                    ans.push_back(matrix[i][left]);
                }
                left++;
            }
        }

        return ans;
    }
};
```

---

# 🔍 Step-by-Step Explanation

Consider:

```text
1   2   3   4
5   6   7   8
9  10  11  12
13 14  15  16
```

Initially:

```text
top = 0
bottom = 3
left = 0
right = 3
```

---

## Step 1 → Left to Right

We traverse the **top row**:

```cpp
for(int j = left; j <= right; j++)
```

```text
1 → 2 → 3 → 4
```

Add:

```text
[1, 2, 3, 4]
```

Now the top row is completed.

Therefore:

```cpp
top++;
```

So:

```text
top = 1
```

Remaining area:

```text
5   6   7   8
9  10  11  12
13 14  15  16
```

---

# Step 2 → Top to Bottom

Now traverse the **right column**.

```cpp
for(int i = top; i <= bottom; i++)
```

We get:

```text
8
12
16
```

Answer:

```text
[1, 2, 3, 4, 8, 12, 16]
```

Right column is completed.

Therefore:

```cpp
right--;
```

Now:

```text
right = 2
```

---

# Step 3 → Right to Left

Now traverse the **bottom row** from right to left.

```cpp
for(int j = right; j >= left; j--)
```

We get:

```text
15 ← 14 ← 13
```

Answer:

```text
[1,2,3,4,8,12,16,15,14,13]
```

Then:

```cpp
bottom--;
```

So:

```text
bottom = 2
```

Remaining:

```text
5   6   7
9  10  11
```

---

# Step 4 → Bottom to Top

Now traverse the **left column** from bottom to top.

```cpp
for(int i = bottom; i >= top; i--)
```

We get:

```text
9
5
```

Answer:

```text
[1,2,3,4,8,12,16,15,14,13,9,5]
```

Then:

```cpp
left++;
```

So:

```text
left = 1
```

Remaining matrix:

```text
6   7
10  11
```

---

# 🔄 Second Round

Now boundaries are:

```text
top = 1
bottom = 2
left = 1
right = 2
```

### Step 1

Top row:

```text
6 → 7
```

```text
top++
```

### Step 2

Right column:

```text
11
```

```text
right--
```

Now:

```text
top = 2
bottom = 2
left = 1
right = 1
```

### Step 3

Bottom row:

```text
10
```

Then:

```text
bottom--
```

Now:

```text
bottom = 1
```

The condition becomes false.

Final:

```text
[1,2,3,4,8,12,16,15,14,13,9,5,6,7,11,10]
```

---

# ⚠️ Why `while(top <= bottom && left <= right)`?

This is the **main condition**.

We should continue only while a valid rectangular area remains.

```cpp
while(top <= bottom && left <= right)
```

If:

```text
top > bottom
```

there are no rows left.

If:

```text
left > right
```

there are no columns left.

So traversal stops.

---

# ⚠️ Why the Two `if` Conditions?

This is **very important**.

Your code has:

```cpp
if(top <= bottom)
```

before traversing bottom → left.

And:

```cpp
if(left <= right)
```

before traversing bottom → top.

These prevent **duplicate elements** when the remaining matrix has only one row or one column.

---

## Example: Single Row

```text
1  2  3  4
```

Step 1 already takes everything:

```text
1 2 3 4
```

Then:

```cpp
top++;
```

Now:

```text
top > bottom
```

So we must NOT traverse the bottom row again.

That's why:

```cpp
if(top <= bottom)
```

---

## Example: Single Column

```text
1
2
3
4
```

Step 2 already takes everything.

After:

```cpp
right--;
```

we get:

```text
left > right
```

So we must NOT traverse the left column again.

That's why:

```cpp
if(left <= right)
```

---

# 🧠 Boundary Movement — Most Important Part

Remember this table:

| Traversal    | What we visit | Boundary update |
| ------------ | ------------- | --------------- |
| Left → Right | Top row       | `top++`         |
| Top → Bottom | Right column  | `right--`       |
| Right → Left | Bottom row    | `bottom--`      |
| Bottom → Top | Left column   | `left++`        |

### Easy Trick

```text
Top    → goes DOWN    → top++
Right  → goes LEFT    → right--
Bottom → goes UP      → bottom--
Left   → goes RIGHT   → left++
```


---

# Complexity

Every element is visited approximately once.

```text
Time  : O(n × m)
Space : O(n × m)
```

Why space is `O(n × m)`?

Because we are storing all matrix elements in:

```cpp
vector<int> ans;
```

If we consider **auxiliary space excluding the output**, then:

```text
Auxiliary Space = O(1)
```

