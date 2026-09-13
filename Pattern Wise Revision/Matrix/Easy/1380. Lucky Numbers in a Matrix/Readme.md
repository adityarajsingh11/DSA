# 📝 LeetCode 1380 - Lucky Numbers in a Matrix

### LeetCode Link

[1380. Lucky Numbers in a Matrix](https://leetcode.com/problems/lucky-numbers-in-a-matrix/)

---

# Problem Statement

A **lucky number** is an element of the matrix which is:

1. The **minimum element in its row**
2. The **maximum element in its column**

Find all lucky numbers.

### Example

```text
matrix =
[
    [3,  7,  8],
    [9, 11, 13],
    [15,16, 17]
]
```

Row minimums:

```text
row 1 → 3
row 2 → 9
row 3 → 15
```

```text
rowMin = [3, 9, 15]
```

Column maximums:

```text
column 1 → 15
column 2 → 16
column 3 → 17
```

```text
colMax = [15, 16, 17]
```

`15` is:

* minimum in its row → ✅
* maximum in its column → ✅

Therefore:

```text
Answer = [15]
```

---

# Core Concept ⭐

Lucky number means:

```text
                 matrix[i][j]
                    /     \
                   ↓       ↓
             Row Minimum  Column Maximum  --> Maintain two Array
                   \       /
                    \     /
                     SAME
                       ↓
                 Lucky Number
```

So for every element:

```cpp
matrix[i][j] == rowMin[i]
&&
matrix[i][j] == colMax[j]
```

---

# Approach

### Step 1: Find minimum of every row

```cpp
rowMin[i] = minimum element of row i
```

Example:

```text
[3, 7, 8]   → 3
[9,11,13]   → 9
[15,16,17]  → 15

rowMin = [3, 9, 15]
```

### Step 2: Find maximum of every column

```cpp
colMax[j] = maximum element of column j
```

```text
Column 0 → max(3,9,15) = 15
Column 1 → max(7,11,16) = 16
Column 2 → max(8,13,17) = 17

colMax = [15,16,17]
```

### Step 3: Check every matrix element

```cpp
if(matrix[i][j] == rowMin[i] &&
   matrix[i][j] == colMax[j])
```

If both conditions are true → lucky number.

---

# Full Code

```cpp
class Solution {
public:
    vector<int> luckyNumbers(vector<vector<int>>& matrix) {

        int n = matrix.size();
        int m = matrix[0].size();

        vector<int> rowMin(n, INT_MAX);
        vector<int> colMax(m, INT_MIN);

        // Find row minimum and column maximum
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                rowMin[i] = min(rowMin[i], matrix[i][j]);

                colMax[j] = max(colMax[j], matrix[i][j]);
            }
        }

        // Find lucky numbers
        vector<int> ans;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(matrix[i][j] == rowMin[i] &&
                   matrix[i][j] == colMax[j]) {

                    ans.push_back(matrix[i][j]);
                }
            }
        }

        return ans;
    }
};
```

---

# Dry Run ⭐

```text
matrix =
[
 [3,  7,  8],
 [9, 11, 13],
 [15,16, 17]
]
```

### Step 1: Row minimum

```text
Row 0 → min(3,7,8) = 3
Row 1 → min(9,11,13) = 9
Row 2 → min(15,16,17) = 15
```

```text
rowMin = [3, 9, 15]
```

### Step 2: Column maximum

```text
Column 0 → max(3,9,15) = 15
Column 1 → max(7,11,16) = 16
Column 2 → max(8,13,17) = 17
```

```text
colMax = [15, 16, 17]
```

### Step 3: Check

| Element | Row minimum? | Column maximum? | Lucky? |
| ------: | :----------: | :-------------: | :----: |
|       3 |       ✅      |        ❌        |    ❌   |
|       7 |       ❌      |        ❌        |    ❌   |
|       8 |       ❌      |        ❌        |    ❌   |
|       9 |       ✅      |        ❌        |    ❌   |
|      11 |       ❌      |        ❌        |    ❌   |
|      13 |       ❌      |        ❌        |    ❌   |
|      15 |       ✅      |        ✅        |    ✅   |
|      16 |       ❌      |        ✅        |    ❌   |
|      17 |       ❌      |        ✅        |    ❌   |

Therefore:

```text
ans = [15]
```

---

# Why `rowMin` and `colMax`? 🧠

Instead of repeatedly finding:

```text
"Is this element minimum in its row?"
"Is this element maximum in its column?"
```

we calculate them **once** and store them.

```text
rowMin
 ↓
[3, 9, 15]

colMax
 ↓
[15,16,17]
```

Then simply compare.

---

# Can We Find Common Elements?

Yes. As you noticed, conceptually we are looking for a value that is present in:

```text
rowMin
   ∩
colMax
```

For the example:

```text
rowMin = [3, 9, 15]
colMax = [15,16,17]

Common = 15
```

```cpp

    vector<int> ans;

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(rowMin[i] == colMax[j]) {
                ans.push_back(rowMin[i]);
            }
        }
    }

```

---

# Complexity

Let matrix size be `n × m`.

### First traversal

```text
O(n × m)
```

### Second traversal

```text
O(n × m)
```

Overall:

```text
Time = O(n × m)
Space = O(n + m)
```

`rowMin` takes `O(n)` and `colMax` takes `O(m)`.
