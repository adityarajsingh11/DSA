# 📝 LeetCode 240 — Search a 2D Matrix II

### LeetCode Link

[240. Search a 2D Matrix II](https://leetcode.com/problems/search-a-2d-matrix-ii/)

### GFG Link

[Search in a row-wise and column-wise sorted matrix](https://www.geeksforgeeks.org/problems/search-in-a-matrix17201720/1)

---

# Problem Statement

Given an `m × n` matrix where:

* Every **row** is sorted in increasing order.
* Every **column** is sorted in increasing order.

Find whether `target` exists in the matrix.

Return:

```text
true  → target exists
false → target doesn't exist
```

### Example

```text
matrix =

1   4   7   11  15
2   5   8   12  19
3   6   9   16  22
10  13  14  17  24
18  21  23  26  30

target = 5
```

Output:

```text
true
```

---

# Core Concept ⭐ — Staircase Search

Is question mein **Binary Search directly apply nahi hota** because matrix ka overall 1D order nahi hai.

But ek important property hai:

```text
Rows  → increasing →
Columns ↓ increasing
```

Isliye hum **top-right corner** se start karte hain.

```text
1   4   7   11  15 ← START
2   5   8   12  19
3   6   9   16  22
10  13  14  17  24
18  21  23  26  30
```

---

# Why Top-Right? 🤔

Suppose current element:

```text
15
```

Iske:

* **Left** mein values smaller hain.
* **Down** mein values larger hain.

So current element se target ko easily eliminate kar sakte hain.

### Case 1: Current > Target

```text
current > target
```

Example:

```text
15 > 5
```

Since **column sorted** hai, neeche jaane par values aur badi hongi.

So neeche jaana useless hai.

👉 **Move Left**

```cpp
j--;
```

---

### Case 2: Current < Target

```text
current < target
```

Example:

```text
4 < 5
```

Since **row sorted** hai, left jaane par values aur chhoti hongi.

So left jaana useless hai.

👉 **Move Down**

```cpp
i++;
```

---

### Case 3: Current == Target

```cpp
return true;
```

---

# Full Code

```cpp
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {

        int n = matrix.size();
        int m = matrix[0].size();

        // Start from top-right
        int i = 0;
        int j = m - 1;

        while(i < n && j >= 0) {

            if(matrix[i][j] == target)
                return true;

            else if(matrix[i][j] > target)
                j--;       // move left

            else
                i++;       // move down
        }

        return false;
    }
};
```

---

# Dry Run ⭐

```text
target = 5
```

Matrix:

```text
1   4   7   11  15
2   5   8   12  19
3   6   9   16  22
10  13  14  17  24
18  21  23  26  30
```

Start:

```text
i = 0
j = 4

matrix[0][4] = 15
```

### Step 1

```text
15 > 5
```

Move left:

```text
j--
```

Now:

```text
1   4   7   11  15
              ↑
```

---

### Step 2

```text
matrix[0][3] = 11
```

```text
11 > 5
```

Move left.

---

### Step 3

```text
matrix[0][2] = 7
```

```text
7 > 5
```

Move left.

---

### Step 4

```text
matrix[0][1] = 4
```

```text
4 < 5
```

Move down:

```text
i++
```

Now:

```text
1   4   7   11  15
    ↑
2   5   8   12  19
    ↑
```

---

### Step 5

```text
matrix[1][1] = 5
```

```text
5 == 5
```

✅ Return `true`.

---

# Why We Never Move Back?

This is the main idea.

At every step, we **eliminate either one complete column or one complete row**.

### If `current > target`

Move left:

```text
↓
15
19
22
24
30
```

Current column ke neeche sab values `15` se greater/equal hain, so target nahi ho sakta.

### If `current < target`

Move down:

```text
1  4  7  11  15
```

Current row mein current ke left ki values aur smaller hain, so target nahi ho sakta.

Therefore every move eliminates possibilities.

---

# Complexity

For an `n × m` matrix:

```text
Time  → O(n + m)
Space → O(1)
```

Why?

Maximum:

```text
n moves down
+
m moves left
```

So:

```text
O(n + m)
```

---

# Method 74 vs Method 240 ⭐

Very important difference:

|                         | LC 74         | LC 240           |
| ----------------------- | ------------- | ---------------- |
| Rows sorted             | ✅             | ✅                |
| Columns sorted          | ❌             | ✅                |
| Entire matrix 1D sorted | ✅             | ❌                |
| Main technique          | Binary Search | Staircase Search |
| Time                    | `O(log(n*m))` | `O(n+m)`         |
| Space                   | `O(1)`        | `O(1)`           |
