
# 📝 LeetCode 118 - Pascal's Triangle

### 🔗 Question Links

**LeetCode:** [118. Pascal's Triangle](https://leetcode.com/problems/pascals-triangle/?utm_source=chatgpt.com)

**GFG:** [Pascal Triangle](https://www.geeksforgeeks.org/problems/pascal-triangle0652/1?utm_source=chatgpt.com)

---

# Problem Statement

Given `numRows`, generate the first `numRows` of **Pascal's Triangle**.

Example:

```text
numRows = 5
```

Output:

```text
        1
       1 1
      1 2 1
     1 3 3 1
    1 4 6 4 1
```

---

# 🧠 Pascal's Triangle Rule

Har row mein:

```text
First element = 1
Last element  = 1
```

Aur **middle elements**:

> Previous row ke 2 adjacent elements ka sum.

Example:

```text
Previous row:

      1   3   3   1
       ↘ ↙ ↘ ↙ ↘ ↙
        4   6   4

Current row:

      1   4   6   4   1
```

So:

```text
1 + 3 = 4
3 + 3 = 6
3 + 1 = 4
```

---

# Core Idea of Your Solution

Tumhara solution 3 steps mein kaam karta hai:

```text
        Start
          ↓
   Current row banao
          ↓
  Sabko initially 1 rakho
          ↓
  Middle elements calculate karo
          ↓
    Row ko ans mein add karo
```

### Overall:

```text
numRows
   ↓
Generate row 0
   ↓
Generate row 1
   ↓
Generate row 2
   ↓
Generate row 3
   ↓
...
```

---

# Code

```cpp
class Solution {
public:
    vector<vector<int>> generate(int numRows) {

        vector<vector<int>> ans;

        for (int i = 0; i < numRows; i++) {

            vector<int> row(i + 1, 1);

            for (int j = 1; j < i; j++) {
                row[j] = ans[i - 1][j - 1] + ans[i - 1][j];
            }

            ans.push_back(row);
        }

        return ans;
    }
};
```

---

## Step 1 — `ans`

```cpp
vector<vector<int>> ans;
```

`ans` ek **2D vector** hai.

Isme saari rows store hongi.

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


## Step 2 — Outer Loop

```cpp
for (int i = 0; i < numRows; i++)
```

Ye **rows generate** karta hai.

Agar:

```text
numRows = 5
```

then:

```text
i = 0
i = 1
i = 2
i = 3
i = 4
```

Total 5 rows.


## Step 3 — Current Row Create Karna

```cpp
vector<int> row(i + 1, 1);
```

Ye line bahut important hai.

Meaning:

> `i + 1` size ka vector banao aur har element ko `1` rakho.

### Examples:

```text
i = 0

row = [1]
```

```text
i = 1

row = [1,1]
```

```text
i = 2

row = [1,1,1]
```

```text
i = 3

row = [1,1,1,1]
```

---

#  🧠 Why `i + 1`?

Pascal's Triangle mein:

```text
Row 0 → 1 element
Row 1 → 2 elements
Row 2 → 3 elements
Row 3 → 4 elements
Row 4 → 5 elements
```

Therefore:

```text
Number of elements = i + 1
```

### Easy Trick

```text
Row number + 1 = elements in that row
```

---

# Why Initially All `1`?

Pascal's Triangle:

```text
        1
       1 1
      1 ? 1
     1 ? ? 1
    1 ? ? ? 1
```

First and last values always `1`.

So we simply create:

```text
[1,1,1,...,1]
```

and later middle values replace kar dete hain.

Example:

```text
Initially:

[1, 1, 1, 1]

After calculation:

[1, 3, 3, 1]
```

---

## Step 4 — Inner Loop

```cpp
for (int j = 1; j < i; j++)
```

Ye **sirf middle elements** ko calculate karta hai.

Why `j = 1`?

Because:

```text
row[0] = 1
```

already correct hai.

Why:

```text
j < i
```

Because last index:

```text
i
```

hota hai.

So:

```text
row[i] = 1
```

already correct hai.

Therefore:

```text
1 ≤ j < i
```

means:

> **Only middle elements.**

---

# Most Important Line

```cpp
row[j] = ans[i - 1][j - 1] + ans[i - 1][j];
```

Iska simple meaning:

> **Current row ka element = Previous row ka upper-left + upper-right.**

### Visual

```text
Previous Row:

        1     2     1
         ↘   ↙ ↘   ↙
           3     3

Current Row:

        1     3     3     1
```

Calculation:

```text
1 + 2 = 3
2 + 1 = 3
```

---

# `ans[i-1]` Ka Meaning

`ans` ke andar previous rows stored hain.

Example:

```text
ans = {

    [1],          // index 0

    [1,1],        // index 1

    [1,2,1],      // index 2

    [1,3,3,1]     // index 3
}
```

If:

```cpp
ans[i - 1]
```

then:

> **Current row se just previous row.**

Example:

```text
i = 3
```

Then:

```text
i - 1 = 2
```

So:

```cpp
ans[i - 1]
```

means:

```text
ans[2] = [1,2,1]
```

---

# 🧠 `ans[i-1][j-1]`

Ye 2D vector hai.

```cpp
ans[i-1][j-1]
```

means:

```text
ans
 ↓
previous row
 ↓
particular element
```

For example:

```cpp
ans[2][0]
```

means:

```text
Row 2 = [1,2,1]
         ↑
        index 0

= 1
```

Similarly:

```cpp
ans[2][1]
```

is:

```text
2
```

So:

```cpp
ans[2][0] + ans[2][1]
```

becomes:

```text
1 + 2 = 3
```

---

# Complete Dry Run — `numRows = 5`

## Initially

```text
ans = []
```


## 🔵 i = 0

Create:

```cpp
vector<int> row(1, 1);
```

So:

```text
row = [1]
```

Inner loop:

```text
j = 1
j < 0 ❌
```

No execution.

Then:

```cpp
ans.push_back(row);
```

Now:

```text
ans = [
    [1]
]
```


## 🔵 i = 1

Create:

```text
row = [1,1]
```

Inner loop:

```text
j = 1
j < 1 ❌
```

Nothing changes.

Add:

```text
ans = [
    [1],
    [1,1]
]
```


## 🔵 i = 2 ⭐

Create:

```text
row = [1,1,1]
```

Inner loop:

```text
j = 1
j < 2 ✅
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

Current row:

```text
[1,2,1]
```

Add:

```text
ans = [
    [1],
    [1,1],
    [1,2,1]
]
```


## i = 3 ⭐

Create:

```text
row = [1,1,1,1]
```

Previous row:

```text
ans[2] = [1,2,1]
```

### j = 1

```cpp
row[1] = ans[2][0] + ans[2][1];
```

```text
= 1 + 2
= 3
```

Now:

```text
row = [1,3,1,1]
```

### j = 2

```cpp
row[2] = ans[2][1] + ans[2][2];
```

```text
= 2 + 1
= 3
```

Now:

```text
row = [1,3,3,1]
```

Add to answer.

## 🔵 i = 4

Create:

```text
row = [1,1,1,1,1]
```

Previous:

```text
ans[3] = [1,3,3,1]
```

### j = 1

```text
1 + 3 = 4
```

### j = 2

```text
3 + 3 = 6
```

### j = 3

```text
3 + 1 = 4
```

Final:

```text
row = [1,4,6,4,1]
```

---

# Full Visual Dry Run

```text
                         i = 0
                           ↓
                           1

                         i = 1
                           ↓
                         1   1

                         i = 2
                           ↓
                        1   2   1
                            ↑
                          1+1

                         i = 3
                           ↓
                     1    3    3    1
                          ↑    ↑
                        1+2  2+1

                         i = 4
                           ↓
                 1    4    6    4    1
                      ↑    ↑    ↑
                    1+3  3+3  3+1
```

---

#  Why `ans.push_back(row)` Comes at the End?

Code:

```cpp
ans.push_back(row);
```

comes **after** calculating the row.

Because current row ko calculate karne ke liye previous row chahiye:

```text
Previous row
     ↓
Calculate current row
     ↓
Current row complete
     ↓
Push into ans
```

If we pushed it before calculation, then `ans` mein incomplete row hoti.

---

# ⏱️ Complexity

If:

```text
n = numRows
```

Total elements generated:

```text
1 + 2 + 3 + ... + n
```

Therefore:

### Time

```text
O(n²)
```

### Space

Output itself contains `O(n²)` elements:

```text
O(n²)
```

So:

```text
Time  = O(n²)
Space = O(n²)
```
