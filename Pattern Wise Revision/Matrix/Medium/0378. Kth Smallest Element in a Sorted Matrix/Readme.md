# 📝 LeetCode 378 — Kth Smallest Element in a Sorted Matrix

### LeetCode Link

[378. Kth Smallest Element in a Sorted Matrix](https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/)

### GFG Link

[Kth element in a sorted matrix](https://www.geeksforgeeks.org/problems/kth-element-in-matrix/1)

---

# Problem Statement

Given an `n × n` matrix where:

* Every **row is sorted**.
* Every **column is sorted**.
* Find the **kth smallest element**.

### Example

```text
matrix =

1   5   9
10  11  13
12  13  15

k = 8
```

Sorted elements:

```text
1  5  9  10  11  12  13  13  15
                     ↑
                    8th
```

Answer:

```text
13
```

---

# Core Concept ⭐ — Binary Search on Answer

Yahan hum directly `kth` element search nahi karte.

Instead, **value range** par Binary Search karte hain.

```text
low  = smallest value
high = largest value
```

For example:

```text
1   5   9
10  11  13
12  13  15

low = 1
high = 15
```

Har `mid` ke liye check karenge:

> **Matrix mein kitne elements `<= mid` hain?**

---

# Main Logic ⭐

Suppose:

```text
mid = 10
```

Matrix:

```text
1   5   9
10  11  13
12  13  15
```

Elements `<= 10`:

```text
1, 5, 9, 10
```

Count = `4`.

Agar:

```text
count < k
```

matlab `kth` element **mid se bada** hai.

So:

```cpp
low = mid + 1;
```

Otherwise:

```text
count >= k
```

matlab answer `mid` ya `mid` se chhota ho sakta hai.

So:

```cpp
high = mid;
```

---

# Method 1 — Custom Binary Search ⭐

Tumhara first solution manually har row mein count karta hai ki kitne elements `<= mid` hain.

```cpp
class Solution {
public:

    int countLessEqual(vector<vector<int>>& matrix, int mid) {

        int count = 0;

        for(int i = 0; i < matrix.size(); i++) {

            int left = 0;
            int right = matrix[i].size();

            while(left < right) {

                int m = left + (right - left) / 2;

                if(matrix[i][m] <= mid)
                    left = m + 1;
                else
                    right = m;
            }

            count += left;
        }

        return count;
    }


    int kthSmallest(vector<vector<int>>& matrix, int k) {

        int n = matrix.size();

        int low = matrix[0][0];
        int high = matrix[n-1][n-1];

        while(low < high) {

            int mid = low + (high - low) / 2;

            int count = countLessEqual(matrix, mid);

            if(count < k)
                low = mid + 1;
            else
                high = mid;
        }

        return low;
    }
};
```

---

# `countLessEqual()` ka Important Part

```cpp
int left = 0;
int right = matrix[i].size();
```

Hum **lower bound type Binary Search** use kar rahe hain.

Goal:

> First position find karo jahan element `mid` se greater ho.

Example:

```text
row = [1, 5, 9, 10, 13]
mid = 10
```

Binary Search ke baad:

```text
left = 4
```

Because:

```text
1  5  9  10 | 13
← 4 elements →
```

So:

```cpp
count += left;
```

means **4 elements ≤ 10**.

---

# Method 2 — `upper_bound()` ⭐⭐

Ye same logic ka **short version** hai.

```cpp
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {

        int n = matrix.size();

        int low = matrix[0][0];
        int high = matrix[n - 1][n - 1];

        while(low < high) {

            int mid = low + (high - low) / 2;

            int count = 0;

            // Count elements <= mid
            for(int i = 0; i < n; i++) {

                count += upper_bound(
                    matrix[i].begin(),
                    matrix[i].end(),
                    mid
                ) - matrix[i].begin();
            }

            if(count < k)
                low = mid + 1;
            else
                high = mid;
        }

        return low;
    }
};
```

---

# `upper_bound()` ⭐

Ye yaad rakho:

```cpp
upper_bound(begin, end, x)
```

returns:

> **first position where element > x**

Example:

```text
row = [1, 5, 9, 10, 13]
x = 10
```

```text
1  5  9  10 | 13
             ↑
        upper_bound
```

Index = `4`.

Therefore:

```cpp
upper_bound(...) - begin()
```

gives:

```text
number of elements <= x
```

So:

```cpp
count += upper_bound(...) - begin();
```

means:

> Count all elements in this row which are `<= mid`.

---

# Dry Run ⭐

```text
matrix =

1   5   9
10  11  13
12  13  15

k = 8
```

Initial:

```text
low = 1
high = 15
```

### Step 1

```text
mid = 8
```

Elements `<= 8`:

```text
1, 5
```

Count:

```text
2
```

Since:

```text
2 < 8
```

Answer is greater than `8`.

```text
low = 9
```

---

### Step 2

```text
low = 9
high = 15

mid = 12
```

Elements `<= 12`:

```text
1, 5, 9,
10, 11,
12
```

Count:

```text
6
```

```text
6 < 8
```

So:

```text
low = 13
```

---

### Step 3

```text
low = 13
high = 15

mid = 14
```

Elements `<= 14`:

```text
1, 5, 9,
10, 11, 13,
12, 13
```

Count:

```text
8
```

Now:

```text
8 >= k
```

So answer could be `14` or smaller.

```text
high = 14
```

---

### Step 4

```text
low = 13
high = 14

mid = 13
```

Elements `<= 13`:

```text
1, 5, 9,
10, 11, 13,
12, 13
```

Count:

```text
8
```

Again:

```text
8 >= 8
```

So:

```text
high = 13
```

Now:

```text
low == high == 13
```

Answer:

```text
13
```

---

# Why `low` and `high` are Values?

Notice:

```cpp
int low = matrix[0][0];
int high = matrix[n-1][n-1];
```

Yahan Binary Search **index par nahi**, **answer ki value par** ho raha hai.

This is called:

> **Binary Search on Answer**

Search space:

```text
[min matrix value ........ max matrix value]
          ↑
      Binary Search
```

---

# Method 1 vs Method 2

|          | Method 1             | Method 2 ⭐         |
| -------- | -------------------- | ------------------ |
| Counting | Manual Binary Search | `upper_bound()`    |
| Concept  | Easy to understand   | Short              |
| Time     | `O(n log n log V)`   | `O(n log n log V)` |
| Space    | `O(1)`               | `O(1)`             |
| Code     | Longer               | Shorter            |

Here `V` represents the **value range**:

```text
V = high - low + 1
```

---

# Complexity

For every `mid`:

```text
n rows
×
O(log n) Binary Search
```

So counting takes:

```text
O(n log n)
```

Outer value Binary Search takes approximately:

```text
O(log V)
```

Therefore:

```text
Time  = O(n log n log V)
Space = O(1)
```

For the `upper_bound()` version, same complexity.


---
---
---

### Note : yahan **`count == k` par `return low` galat hai**. (Leetcode pr kiya h code)

### Problem

Suppose:

```text
matrix =
1   2
3   100

k = 3
```

Sorted elements:

```text
1  2  3  100
      ↑
    3rd = 3
```

Suppose kisi iteration mein:

```text
low = 2
high = 3
mid = 2
```

`mid = 2` ke liye:

```text
count = 2
```

So:

```cpp
count < k
```

→

```cpp
low = mid + 1;
```

Now:

```text
low = 3
high = 3
```

Loop end → `return low` → `3` ✅

---

### Ab `count == k` ka important point

Suppose:

```text
low = 1
high = 100
mid = 50
```

Aur:

```text
count = 3
k = 3
```

Iska **sirf itna matlab hai**:

> 3 elements `<= 50` hain.

It does **NOT** mean:

> 3rd smallest element = `low`.

Actually 3rd smallest **50 ya usse chhota** ho sakta hai.

Example:

```text
1  2  3  100
```

`mid = 50`

```text
elements <= 50:
1, 2, 3

count = 3 = k
```

But:

```text
low = 1
```

Agar tum:

```cpp
if(count == k)
return low;
```

karoge, answer `1` return hoga ❌

Correct answer `3` hai.

---

### Then `count == k` par kya karna hai?

**Kuch special nahi.**

Simply:

```cpp
if(count < k)
    low = mid + 1;
else
    high = mid;
```

Because `count >= k` means:

> `mid` ke andar/pehle hi kth element mil sakta hai.

So `mid` ko discard nahi karna.

### Correct code

```cpp
if(count < k)
    low = mid + 1;
else
    high = mid;
```

Finally:

```cpp
return low;
```
