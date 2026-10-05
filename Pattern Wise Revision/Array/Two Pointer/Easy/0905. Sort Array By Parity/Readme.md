# 📝 LeetCode 905 - Sort Array By Parity

### LeetCode Link

[905. Sort Array By Parity](https://leetcode.com/problems/sort-array-by-parity/)

### GFG Link

[Sort in Specific Order](https://www.geeksforgeeks.org/problems/sort-in-specific-order2422/1)

### Important Difference

Both questions are based on **separating odd and even numbers**, but their final ordering is different.

| Problem    | Odd Numbers | Even Numbers |
| ---------- | ----------- | ------------ |
| **LC 905** | Any order   | Any order    |
| **GFG**    | Descending  | Ascending    |

---

# 1️⃣ LeetCode 905 — Sort Array By Parity

## Problem Statement

Given an integer array `nums`, rearrange the array so that:

* All **even numbers** come first.
* All **odd numbers** come after them.

The relative order does **not** matter.

Example:

```text
Input:
[3, 1, 2, 4]

Output:
[2, 4, 3, 1]
```

Another valid answer can be:

```text
[4, 2, 1, 3]
```

because all even numbers are before all odd numbers.

---

# Core Concept ⭐

### Two Pointers + Separate Result Array

We use:

```cpp
int start = 0;
int end = nums.size() - 1;
```

* `start` → next position for an **even** number
* `end` → next position for an **odd** number

Diagram:

```text
        Even positions        Odd positions
             ↓                      ↓
        start →                ← end

[  _   _   _   _   _   _  ]
    →                   ←
```

---

# Full Code

```cpp
class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {

        vector<int> ans(nums.size());

        int start = 0;
        int end = nums.size() - 1;

        for(int i = 0; i < nums.size(); i++) {

            if(nums[i] % 2 == 0) {
                // Even → put from left
                ans[start] = nums[i];
                start++;
            }
            else {
                // Odd → put from right
                ans[end] = nums[i];
                end--;
            }
        }

        return ans;
    }
};
```

---

# How It Works

Suppose:

```text
nums = [3, 1, 2, 4]
```

Initially:

```text
start = 0
end = 3

ans = [_, _, _, _]
```

### `3`

Odd:

```text
ans[end] = 3
ans[3] = 3
```

```text
[_, _, _, 3]
```

Then:

```text
end = 2
```


### `1`

Odd:

```text
ans[2] = 1
```

```text
[_, _, 1, 3]
```

Then:

```text
end = 1
```

---

### `2`

Even:

```text
ans[0] = 2
```

```text
[2, _, 1, 3]
```

Then:

```text
start = 1
```


### `4`

Even:

```text
ans[1] = 4
```

```text
[2, 4, 1, 3]
```

Final:

```text
[2, 4, 1, 3]
```

---

# 🔑 Why Two Pointers?

We already know the final structure:

```text
[ EVEN EVEN EVEN | ODD ODD ODD ]
```

So:

```text
start → fills from left
end   → fills from right
```

For every number:

```text
Even → start++
Odd  → end--
```

This avoids sorting because **we don't care about order within even/odd groups**.

---

# ⏱️ Complexity

Let `n = nums.size()`.

### Time

```text
O(n)
```

We traverse the array only once.

### Space

```text
O(n)
```

We create the `ans` array of size `n`.

---
---

# 2️⃣ GFG — Sort in Specific Order

## Problem Statement

Given an array, arrange it so that:

1. **Odd numbers** come first in **descending order**.
2. **Even numbers** come after them in **ascending order**.

Example:

```text
Input:
[1, 2, 3, 5, 4, 7, 10]
```

Separate:

```text
Odd:
[1, 3, 5, 7]

Even:
[2, 4, 10]
```

Sort:

```text
Odd descending:
[7, 5, 3, 1]

Even ascending:
[2, 4, 10]
```

Final:

```text
[7, 5, 3, 1, 2, 4, 10]
```

---

# Core Concept ⭐

### Segregation + Sorting + Merging

We divide the problem into 3 steps:

```text
Original Array
      ↓
 Separate
   ↙     ↘
 Odd    Even
  ↓       ↓
DESC     ASC
   ↘     ↙
    Merge
      ↓
   Answer
```

---

# Code

```cpp
class Solution {
public:
    void sortIt(vector<int>& nums) {

        vector<int> odd;
        vector<int> even;

        // Separate odd and even numbers
        for(int i = 0; i < nums.size(); i++) {

            if(nums[i] % 2 == 0) {
                even.push_back(nums[i]);
            }
            else {
                odd.push_back(nums[i]);
            }
        }

        // Odd → descending
        sort(odd.begin(), odd.end(), greater<int>());

        // Even → ascending
        sort(even.begin(), even.end());

        // Put odd numbers first
        int index = 0;

        for(int i = 0; i < odd.size(); i++) {
            nums[index] = odd[i];
            index++;
        }

        // Put even numbers after odd
        for(int i = 0; i < even.size(); i++) {
            nums[index] = even[i];
            index++;
        }
    }
};
```

---

## Step 1 — Separate Odd and Even

```cpp
vector<int> odd;
vector<int> even;
```

Then:

```cpp
if(nums[i] % 2 == 0)
    even.push_back(nums[i]);
else
    odd.push_back(nums[i]);
```

For:

```text
[1, 2, 3, 5, 4, 7, 10]
```

we get:

```text
odd  = [1, 3, 5, 7]
even = [2, 4, 10]
```



## Step 2 — Sort

### Odd → Descending

```cpp
sort(odd.begin(), odd.end(), greater<int>());
```

```text
[1, 3, 5, 7]
        ↓
[7, 5, 3, 1]
```

### Even → Ascending

```cpp
sort(even.begin(), even.end());
```

```text
[2, 4, 10]
```

already ascending.


## Step 3 — Merge

Start:

```text
index = 0
```

Put odd numbers first:

```text
nums[0] = 7
nums[1] = 5
nums[2] = 3
nums[3] = 1
```

Now:

```text
[7, 5, 3, 1, _, _, _]
```

`index` is now `4`.

Put even numbers:

```text
nums[4] = 2
nums[5] = 4
nums[6] = 10
```

Final:

```text
[7, 5, 3, 1, 2, 4, 10]
```

---

# 🔍 Main Difference Between Both Solutions

### LeetCode 905

We **don't need sorting**.

Requirement:

```text
Even → left
Odd  → right
```

Therefore:

```text
Two Pointers
```

```text
Time  = O(n)
Space = O(n)
```

---

### GFG Sort in Specific Order

Here actual ordering is required:

```text
Odd  → descending
Even → ascending
```

Therefore:

```text
Separate
   ↓
Sort
   ↓
Merge
```

```text
Time  = O(n log n)
Space = O(n)
```
