
# 📝 Leetcode 119 - Pascal's Triangle II

### Leetcode Link

[LeetCode 119 – Pascal's Triangle II](https://leetcode.com/problems/pascals-triangle-ii/?utm_source=chatgpt.com)

### GFG Link

[Pascal Triangle – GFG](https://www.geeksforgeeks.org/pascal-triangle/?utm_source=chatgpt.com)

> ⭐ **Related to LeetCode 118 – Pascal's Triangle**
> 118 mein complete triangle banta hai, whereas 119 mein **sirf `rowIndex` wali row** chahiye.

---

# Problem Statement

Given an integer `rowIndex`, return the **rowIndex-th row** of Pascal's Triangle.

⚠️ **Index 0 se start hota hai.**

For example:

```text
rowIndex = 0 → [1]

rowIndex = 1 → [1, 1]

rowIndex = 2 → [1, 2, 1]

rowIndex = 3 → [1, 3, 3, 1]

rowIndex = 4 → [1, 4, 6, 4, 1]
```

### Example

```text
Input:
rowIndex = 3

Output:
[1, 3, 3, 1]
```

Pascal's Triangle:

```text
              1              ← row 0
            1   1            ← row 1
          1   2   1          ← row 2
        1   3   3   1        ← row 3
      1   4   6   4   1      ← row 4
```

So:

```text
rowIndex = 3
            ↓
        [1  3  3  1]
```

---

# Core Concept ⭐

Pascal's Triangle ka main rule:

```text
First element = 1
Last element  = 1

Middle element =
Upper-Left + Upper-Right
```

Example:

```text
          1   3   3   1
            ↖ ↑ ↗
             3

3 = 1 + 2
```

For:

```text
        1   3   3   1
      1   2   1
```

Current `3`:

```text
1 + 2 = 3
```

Current next `3`:

```text
2 + 1 = 3
```

---

# Important Difference: 118 vs 119 ⭐

### LeetCode 118

```text
Input: 5

Output:
[
 [1],
 [1,1],
 [1,2,1],
 [1,3,3,1],
 [1,4,6,4,1]
]
```

➡️ **All rows return karni hain.**

### LeetCode 119

```text
Input: 4

Output:
[1,4,6,4,1]
```

➡️ **Only one row return karni hai.**

But tumhare code mein internally saari rows ban rahi hain.

---

# Code

```cpp
class Solution {
public:
    vector<int> getRow(int rowIndex) {

        vector<vector<int>> ans;

        for (int i = 0; i <= rowIndex; i++) {

            vector<int> row(i + 1, 1);

            for (int j = 1; j < i; j++) {
                row[j] = ans[i - 1][j - 1] + ans[i - 1][j];
            }

            ans.push_back(row);
        }

        return ans[rowIndex];
    }
};
```

---

# Code Explanation 🔍

## `vector<vector<int>> ans;`

```cpp
vector<vector<int>> ans;
```

Ye ek **2D vector** hai.

Isme Pascal Triangle ki saari rows store hongi.

Initially:

```text
ans = []
```

After row 0:

```text
ans = [
    [1]
]
```

After row 1:

```text
ans = [
    [1],
    [1,1]
]
```

After row 2:

```text
ans = [
    [1],
    [1,1],
    [1,2,1]
]
```

---

## Outer Loop

```cpp
for (int i = 0; i <= rowIndex; i++)
```

Ye rows create karta hai.

Agar:

```text
rowIndex = 4
```

then:

```text
i = 0
i = 1
i = 2
i = 3
i = 4
```

Total **5 rows** banengi.

Why `<=`?

Because `rowIndex` wali row bhi create karni hai.

```text
rowIndex = 4

Required rows:
0
1
2
3
4  ← required
```

---

## Current Row Create Karna

```cpp
vector<int> row(i + 1, 1);
```

Ye bahut important line hai.

Syntax:

```cpp
vector<int> row(size, value);
```

So:

```cpp
vector<int> row(i + 1, 1);
```

means:

> `i+1` size ka vector banao aur har position par `1` rakho.

### Example

For `i = 0`

```cpp
vector<int> row(1,1);
```

```text
[1]
```

For `i = 1`

```cpp
vector<int> row(2,1);
```

```text
[1,1]
```

For `i = 2`

```cpp
vector<int> row(3,1);
```

```text
[1,1,1]
```

For `i = 3`

```text
[1,1,1,1]
```

So initially every row:

```text
[1, 1, 1, 1, ...]
```

---

## Middle Elements Calculate Karna

```cpp
for (int j = 1; j < i; j++)
```

Ye loop **middle elements** ke liye hai.

Hum `j = 1` se start kar rahe hain because:

```text
first element = 1
```

already hai.

Aur:

```cpp
j < i
```

because last element bhi:

```text
1
```

already hai.

### Example

For:

```text
i = 4
```

row:

```text
[1, 1, 1, 1, 1]
 ↑           ↑
first       last
```

We only calculate:

```text
     ↑  ↑  ↑
    j=1 2 3
```

Therefore:

```cpp
j = 1
j = 2
j = 3
```

---

## Most Important Line ⭐⭐⭐

```cpp
row[j] = ans[i - 1][j - 1] + ans[i - 1][j];
```

Iska simple meaning:

> Current row ka middle element = previous row ke adjacent 2 elements ka sum.

Diagram:

```text
Previous Row:

       1    3    3    1
        ↘  ↙
          6

Current Row:

       1    4    6    4    1
```

For `6`:

```text
3 + 3 = 6
```

---

# `ans[i-1]` ka meaning

```cpp
ans[i - 1]
```

means:

> Previous row

Example:

```text
i = 4

i - 1 = 3
```

So:

```cpp
ans[3]
```

means row 3:

```text
[1,3,3,1]
```

---

# `ans[i-1][j-1]`

Previous row ka **left element**.

# `ans[i-1][j]`

Previous row ka **right element**.

So:

```cpp
row[j] =
    previous row's left
    +
    previous row's right
```

---

## Current Row ko `ans` mein Store Karna

```cpp
ans.push_back(row);
```

Current row complete hone ke baad usko triangle mein add kar dete hain.

Example:

```text
row = [1,3,3,1]
```

Then:

```cpp
ans.push_back(row);
```

becomes:

```text
ans = [
    [1],
    [1,1],
    [1,2,1],
    [1,3,3,1]
]
```

---

## Final Answer

```cpp
return ans[rowIndex];
```

Humko complete triangle nahi chahiye.

Sirf required row chahiye.

Example:

```text
rowIndex = 3
```

Then:

```cpp
return ans[3];
```

Output:

```text
[1,3,3,1]
```

---

#  Detailed Dry Run

Let's take:

```text
rowIndex = 4
```

Required output:

```text
[1,4,6,4,1]
```

---

## i = 0

```cpp
vector<int> row(1,1);
```

So:

```text
row = [1]
```

Inner loop:

```cpp
for(j=1; j<0; j++)
```

Condition false.

Then:

```cpp
ans.push_back(row);
```

Now:

```text
ans =
[
 [1]
]
```

---

## i = 1

Create:

```text
row = [1,1]
```

Inner loop:

```text
j = 1

Condition:
1 < 1 ❌
```

No middle element.

Store:

```text
ans =
[
 [1],
 [1,1]
]
```

---

## i = 2

Create:

```text
row = [1,1,1]
```

Inner loop:

```text
j = 1
```

Condition:

```text
1 < 2 ✅
```

Calculate:

```cpp
row[1] = ans[1][0] + ans[1][1];
```

Previous row:

```text
ans[1] = [1,1]
```

Therefore:

```text
row[1] = 1 + 1
       = 2
```

Row becomes:

```text
[1,2,1]
```

Store:

```text
ans =
[
 [1],
 [1,1],
 [1,2,1]
]
```

---

## i = 3

Create:

```text
row = [1,1,1,1]
```

### j = 1

```cpp
row[1] = ans[2][0] + ans[2][1];
```

Previous row:

```text
[1,2,1]
 ↑ ↑
```

So:

```text
1 + 2 = 3
```

Row:

```text
[1,3,1,1]
```

### j = 2

```cpp
row[2] = ans[2][1] + ans[2][2];
```

```text
2 + 1 = 3
```

Row:

```text
[1,3,3,1]
```

Store:

```text
ans =
[
 [1],
 [1,1],
 [1,2,1],
 [1,3,3,1]
]
```

---

## i = 4 ⭐

Create:

```text
row = [1,1,1,1,1]
```

### j = 1

```text
row[1] = ans[3][0] + ans[3][1]
```

Previous row:

```text
[1,3,3,1]
 ↑ ↑
```

```text
1 + 3 = 4
```

Row:

```text
[1,4,1,1,1]
```


### j = 2

```text
row[2] = ans[3][1] + ans[3][2]
```

```text
3 + 3 = 6
```

Row:

```text
[1,4,6,1,1]
```


### j = 3

```text
row[3] = ans[3][2] + ans[3][3]
```

```text
3 + 1 = 4
```

Row:

```text
[1,4,6,4,1]
```

Store:

```text
ans =
[
 [1],
 [1,1],
 [1,2,1],
 [1,3,3,1],
 [1,4,6,4,1]
]
```

Finally:

```cpp
return ans[4];
```

Output:

```text
[1,4,6,4,1]
```


---

# Why Do We Need the Inner Loop? 🤔

Outer loop:

```cpp
for(int i = 0; i <= rowIndex; i++)
```

➡️ **Rows banata hai.**

Inner loop:

```cpp
for(int j = 1; j < i; j++)
```

➡️ **Current row ke middle elements calculate karta hai.**

Think:

```text
Outer loop
    ↓
Which row?

Inner loop
    ↓
Which element of that row?
```

Example:

```text
i = 4

        j=0   j=1   j=2   j=3   j=4
         ↓     ↓     ↓     ↓     ↓
row =   [1]   [4]   [6]   [4]   [1]
         ↑                         ↑
       already 1                 already 1

               ↑     ↑     ↑
             calculate these
```

---

# Why `j = 1`?

Because first element always:

```text
1
```

Already initialized.

# Why `j < i`?

Because last element also always:

```text
1
```

Already initialized.

Therefore:

```cpp
for(int j = 1; j < i; j++)
```

means:

> **First and last ko chhodkar sirf middle elements calculate karo.**

---

# Complexity

Let `n = rowIndex`.

Tumhare code mein rows:

```text
1 + 2 + 3 + ... + (n+1)
```

elements create hote hain.

### Time Complexity

```text
O(n²)
```

Because complete triangle construct kar rahe ho.

### Space Complexity

```text
O(n²)
```

Because:

```cpp
vector<vector<int>> ans;
```

mein **all rows store** ho rahi hain.

⚠️ Although output only one row hai, tumhari implementation internally complete triangle store karti hai.

---

# Can We Optimize Space? ⭐

Yes.

119 mein sirf ek row chahiye, so theoretically hum:

```text
O(n²) space
```

ki jagah:

```text
O(n) space
```

mein bhi kar sakte hain.

For example, one-vector approach:

```cpp
class Solution {
public:
    vector<int> getRow(int rowIndex) {

        vector<int> row(rowIndex + 1, 1);

        for (int i = 2; i <= rowIndex; i++) {

            for (int j = i - 1; j >= 1; j--) {
                row[j] = row[j] + row[j - 1];
            }
        }

        return row;
    }
};
```
