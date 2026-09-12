# 📝 GFG – Kth Element of Spiral Matrix

### GFG Link

[Kth element of spiral matrix](https://www.geeksforgeeks.org/problems/kth-element-of-spiral-matrix/1)

### Problem Statement

Given a matrix and an integer `k`, return the **k-th element** when the matrix is traversed in **spiral order**.

> `k` is **1-based**, so the first element is at position `k = 1`.

### Example

```text
Matrix:
1  2  3
4  5  6
7  8  9
```

Spiral order:

```text
1 → 2 → 3 → 6 → 9 → 8 → 7 → 4 → 5
```

If:

```text
k = 5
```

Answer:

```text
9
```

---

# Core Concept ⭐

This is the **same boundary traversal pattern** as **Spiral Matrix (LC 54)**.

We maintain 4 boundaries:

```cpp
top, bottom, left, right
```

And traverse:

```text
1. Left → Right
2. Top → Bottom
3. Right → Left
4. Bottom → Top
```

But here we **don't need the complete spiral array**.

We only need to know when we reach the `k-th` element.

---

# Solution 1️⃣ – Store Spiral Elements

### Code

```cpp
class Solution {
public:
    int findK(vector<vector<int>> &mat, int k) {

        int n = mat.size();
        int m = mat[0].size();

        vector<int> ans;

        int top = 0, bottom = n - 1;
        int left = 0, right = m - 1;

        while (top <= bottom && left <= right) {

            // Left → Right
            for (int j = left; j <= right; j++) {
                ans.push_back(mat[top][j]);
            }
            top++;

            // Top → Bottom
            for (int i = top; i <= bottom; i++) {
                ans.push_back(mat[i][right]);
            }
            right--;

            // Right → Left
            if (top <= bottom) {
                for (int j = right; j >= left; j--) {
                    ans.push_back(mat[bottom][j]);
                }
                bottom--;
            }

            // Bottom → Top
            if (left <= right) {
                for (int i = bottom; i >= top; i--) {
                    ans.push_back(mat[i][left]);
                }
                left++;
            }
        }

        return ans[k - 1];
    }
};
```

### How it works?

It first creates the complete spiral:

```text
ans = [1,2,3,6,9,8,7,4,5]
```

Then:

```cpp
return ans[k - 1];
```

Why `k - 1`?

Because `k` is **1-based**, while vector indexing is **0-based**.

```text
k = 1 → ans[0]
k = 2 → ans[1]
k = 5 → ans[4]
```

### Complexity

```text
Time  : O(n × m)
Space : O(n × m)
```

The extra space is because we store the complete spiral in `ans`.

---

# Solution 2️⃣ – Without Extra Array ⭐

This is the **better approach**.

Instead of storing every element, maintain:

```cpp
int count = 0;
```

Every time we visit an element:

```cpp
count++;
```

When:

```cpp
count == k
```

we immediately return that element.

### Code

```cpp
class Solution {
public:
    int findK(vector<vector<int>> &mat, int k) {

        int n = mat.size();
        int m = mat[0].size();

        int top = 0, bottom = n - 1;
        int left = 0, right = m - 1;

        int count = 0;

        while (top <= bottom && left <= right) {

            // Left → Right
            for (int j = left; j <= right; j++) {
                count++;

                if (count == k)
                    return mat[top][j];
            }
            top++;

            // Top → Bottom
            for (int i = top; i <= bottom; i++) {
                count++;

                if (count == k)
                    return mat[i][right];
            }
            right--;

            // Right → Left
            if (top <= bottom) {
                for (int j = right; j >= left; j--) {
                    count++;

                    if (count == k)
                        return mat[bottom][j];
                }
                bottom--;
            }

            // Bottom → Top
            if (left <= right) {
                for (int i = bottom; i >= top; i--) {
                    count++;

                    if (count == k)
                        return mat[i][left];
                }
                left++;
            }
        }

        return -1;
    }
};
```

---

# Dry Run – Solution 2

Matrix:

```text
1  2  3
4  5  6
7  8  9
```

Suppose:

```text
k = 5
```

### Left → Right

```text
1 → 2 → 3
```

| Element | count |
| ------- | ----: |
| 1       |     1 |
| 2       |     2 |
| 3       |     3 |

Now:

```text
top++
```

### Top → Bottom

```text
6 → 9
```

| Element | count |
| ------- | ----: |
| 6       |     4 |
| 9       |     5 |

Now:

```cpp
if(count == k)
    return mat[i][right];
```

Since:

```text
count = 5
k = 5
```

we immediately return:

```text
9
```

No need to traverse the remaining elements.

---

# Solution 1 vs Solution 2

|                    | Solution 1   | Solution 2 ⭐       |
| ------------------ | ------------ | ------------------ |
| Approach           | Store spiral | Directly find k-th |
| Extra array        | Yes          | No                 |
| Time               | O(n×m)       | O(n×m)             |
| Extra Space        | O(n×m)       | O(1)               |
| Easy to understand | ✅            | ✅                  |
| Preferred          | Good         | **Better**         |


### Interview Trick ⭐

> **If you only need the K-th element, don't create the complete spiral array — use `count` and return when `count == k`.**
