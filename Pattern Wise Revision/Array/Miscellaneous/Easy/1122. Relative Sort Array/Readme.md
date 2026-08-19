

# 📝  Leetcode 1122. Relative Sort Array

### 🔗 Question Link

**LeetCode:** [1122. Relative Sort Array](https://leetcode.com/problems/relative-sort-array/submissions/?envId=array&envType=problem-list-v2&utm_source=chatgpt.com)

The problem requires elements appearing in `arr2` to follow **the order of `arr2`**, while elements not present in `arr2` go at the end in **ascending order**.

---

# Problem Statement

Given two arrays:

```text
arr1
arr2
```

Sort `arr1` according to the **relative order given by `arr2`**.

### Rules ⭐

1. Jo elements `arr2` mein hain:

   * unko `arr2` ke order mein rakho.
2. Agar koi element `arr1` mein multiple times hai:

   * uski **saari occurrences** ek saath aayengi.
3. Jo elements `arr2` mein nahi hain:

   * unko end mein rakho.
   * ascending order mein.

---

# Example

```text
arr1 = [2,3,1,3,2,4,6,7,9,2,19]

arr2 = [2,1,4,3,9,6]
```

`arr2` ka order:

```text
2 → 1 → 4 → 3 → 9 → 6
```

Now `arr1` mein:

```text
2 → 3 times
1 → 1 time
4 → 1 time
3 → 2 times
9 → 1 time
6 → 1 time
```

So first part:

```text
2 2 2 | 1 | 4 | 3 3 | 9 | 6
```

Remaining elements:

```text
7, 19
```

Sort:

```text
7, 19
```

### ✅ Final Answer

```text
[2,2,2,1,4,3,3,9,6,7,19]
```

---

# Core Idea of Your Solution

Tumhari approach basically:

```text
arr1
 ↓
Find elements according to arr2
 ↓
ans
 ↓
Find remaining elements
 ↓
sort remaining
 ↓
append to ans
```

Diagram:

```text
             arr1
               │
       ┌───────┴────────┐
       ↓                ↓
Elements in arr2    Not in arr2
       │                │
       ↓                ↓
arr2 ke order       Store separately
       │                │
       │                ↓
       │             sort()
       │                │
       └───────┬────────┘
               ↓
             ans
```

---

# 🌟 Method Used in Your Code

Your code uses:

```text
Nested Loops + Sorting
```

There are **two major parts**.

### Part 1

For every element of `arr2`, find all matching elements in `arr1`.

### Part 2

Find elements of `arr1` that don't occur in `arr2`, sort them, and append.

---

# Code

```cpp
class Solution {
public:
    vector<int> relativeSortArray(vector<int>& arr1, vector<int>& arr2) {

        vector<int> ans;

        // Elements present in arr2
        for (int i = 0; i < arr2.size(); i++) {

            for (int j = 0; j < arr1.size(); j++) {

                if (arr1[j] == arr2[i]) {
                    ans.push_back(arr1[j]);
                }
            }
        }

        // Remaining elements
        vector<int> remaining;

        for (int i = 0; i < arr1.size(); i++) {

            bool found = false;

            for (int j = 0; j < arr2.size(); j++) {

                if (arr1[i] == arr2[j]) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                remaining.push_back(arr1[i]);
            }
        }

        sort(remaining.begin(), remaining.end());

        // Add remaining elements
        for (int i = 0; i < remaining.size(); i++) {
            ans.push_back(remaining[i]);
        }

        return ans;
    }
};
```

---

# 🔍 Code Explanation

## Step 1 — Create Answer

```cpp
vector<int> ans;
```

Isme final sorted result store hoga.


# ⭐ Process Elements According to `arr2`

```cpp
for (int i = 0; i < arr2.size(); i++)
```

Hum `arr2` ko left to right traverse kar rahe hain.

Example:

```text
arr2 = [2, 1, 4, 3, 9, 6]

        ↑
        i
```

First:

```text
2
```

Then:

```text
1
```

Then:

```text
4
```

etc.

### Why?

Because question says:

> `arr1` mein elements ka relative order `arr2` ke order jaisa hona chahiye.


# Find All Occurrences

Inside:

```cpp
for (int j = 0; j < arr1.size(); j++)
```

we search entire `arr1`.

```cpp
if (arr1[j] == arr2[i])
```

If match:

```cpp
ans.push_back(arr1[j]);
```

### Example

```text
arr1 = [2,3,1,3,2,4,...]
```

For:

```text
arr2[i] = 2
```

we scan `arr1`:

```text
2 → match ✅
3 → no
1 → no
3 → no
2 → match ✅
...
2 → match ✅
```

Therefore:

```text
ans = [2,2,2]
```

Then `arr2` moves to `1`.

```text
ans = [2,2,2,1]
```

Then `4`.

```text
ans = [2,2,2,1,4]
```

And so on.

---

# 🧩 Visual Dry Run — Part 1

```text
arr1 = [2,3,1,3,2,4,6,7,9,2,19]

arr2 = [2,1,4,3,9,6]
        ↑
```

### `arr2[i] = 2`

Find all `2`:

```text
2 3 1 3 2 4 6 7 9 2 19
↑       ↑           ↑
```

Add:

```text
ans = [2,2,2]
```


### `arr2[i] = 1`

```text
2 3 1 3 2 4 6 7 9 2 19
    ↑
```

```text
ans = [2,2,2,1]
```


### `arr2[i] = 4`

```text
2 3 1 3 2 4 6 7 9 2 19
          ↑
```

```text
ans = [2,2,2,1,4]
```


### `arr2[i] = 3`

There are two `3`s:

```text
2 3 1 3 2 4 6 7 9 2 19
  ↑     ↑
```

```text
ans = [2,2,2,1,4,3,3]
```


### `arr2[i] = 9`

```text
ans = [2,2,2,1,4,3,3,9]
```

### `arr2[i] = 6`

```text
ans = [2,2,2,1,4,3,3,9,6]
```

---

# Part 2 — Find Remaining Elements

Now some elements of `arr1` are already placed.

We need elements which are:

```text
arr1 mein hain
BUT
arr2 mein nahi hain
```

Example:

```text
arr1 = [2,3,1,3,2,4,6,7,9,2,19]

arr2 = [2,1,4,3,9,6]
```

Check:

```text
2 → present in arr2 → ignore
3 → present → ignore
1 → present → ignore
3 → present → ignore
2 → present → ignore
4 → present → ignore
6 → present → ignore
7 → NOT present → take
9 → present → ignore
2 → present → ignore
19 → NOT present → take
```

So:

```text
remaining = [7,19]
```

---

# 🔍 `found` Variable

Code:

```cpp
bool found = false;
```

Initially assume:

```text
element arr2 mein nahi hai
```

Then:

```cpp
for (int j = 0; j < arr2.size(); j++)
```

Search the element.

If found:

```cpp
if (arr1[i] == arr2[j]) {
    found = true;
    break;
}
```

Meaning:

```text
Element mil gaya
     ↓
found = true
     ↓
break
```

If complete loop ke baad:

```cpp
if (!found)
```

then element `arr2` mein nahi mila.

So:

```cpp
remaining.push_back(arr1[i]);
```

---

# 🧠 Why `break`?

Suppose:

```text
arr1[i] = 7
```

and:

```text
arr2 = [2,1,4,3,9,6]
```

Once we check:

```text
7 ≠ 2
7 ≠ 1
7 ≠ 4
7 ≠ 3
7 ≠ 9
7 ≠ 6
```

we know `7` isn't there.

For an element that matches, as soon as we find it:

```text
7 == 7
```

we don't need to check the rest.

So:

```cpp
break;
```

saves unnecessary comparisons for that element.

---

# Sort Remaining Elements

After finding:

```text
remaining = [19,7]
```

we need ascending order.

So:

```cpp
sort(remaining.begin(), remaining.end());
```

gives:

```text
[7,19]
```

Then append:

```cpp
ans.push_back(remaining[i]);
```

Final:

```text
[2,2,2,1,4,3,3,9,6,7,19]
```

---

# Complete Dry Run

### Input

```text
arr1 = [2,3,1,3,2,4,6,7,9,2,19]

arr2 = [2,1,4,3,9,6]
```

### Phase 1

```text
arr2 = 2
→ find 2 in arr1
→ [2,2,2]
```

```text
arr2 = 1
→ find 1
→ [2,2,2,1]
```

```text
arr2 = 4
→ find 4
→ [2,2,2,1,4]
```

```text
arr2 = 3
→ find 3,3
→ [2,2,2,1,4,3,3]
```

```text
arr2 = 9
→ find 9
→ [2,2,2,1,4,3,3,9]
```

```text
arr2 = 6
→ find 6
→ [2,2,2,1,4,3,3,9,6]
```

### Phase 2

Remaining:

```text
7, 19
```

```text
sort → [7,19]
```

### Phase 3

Append:

```text
[2,2,2,1,4,3,3,9,6] + [7,19]
```

### ✅ Final

```text
[2,2,2,1,4,3,3,9,6,7,19]
```

---

# Important Observation

Notice something interesting:

```text
arr2 = [2,1,4,3,9,6]
```

`arr2` tells us the **priority/order**.

Think of it like:

```text
Priority:

2 → 1st
1 → 2nd
4 → 3rd
3 → 4th
9 → 5th
6 → 6th
```

Any element not in this priority list:

```text
7, 19
```

goes at the end in normal ascending order.

So:

```text
arr2 = Custom Ordering
```

---

# ⚠️ Important Point About Your Approach

Your solution is **correct**, but it is not the most efficient approach.

You repeatedly search:

```text
arr2 × arr1
```

and later:

```text
arr1 × arr2
```

So the approach is roughly:

```text
O(N × M)
```

for the nested loops, plus:

```text
O(K log K)
```

for sorting remaining elements.

Overall:

```text
Time = O(N × M + K log K)
```

where:

```text
N = arr1.size()
M = arr2.size()
K = number of remaining elements
```

Space:

```text
O(N)
```

because of `ans` and `remaining`.

