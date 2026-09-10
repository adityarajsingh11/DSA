# 📝 LeetCode 18 - 4Sum

### LeetCode Link

[4Sum](https://leetcode.com/problems/4sum/)

### GFG Link

[4 Sum - Find Quads with Given Sum](https://www.geeksforgeeks.org/problems/find-all-four-sum-numbers/0)

---

# Problem Statement

Given an integer array `nums` and an integer `target`, find **all unique quadruplets** `[nums[a], nums[b], nums[c], nums[d]]` such that:

```text
a < b < c < d
```

and:

```text
nums[a] + nums[b] + nums[c] + nums[d] = target
```

The answer should **not contain duplicate quadruplets**.

### Example

```text
nums = [1, 0, -1, 0, -2, 2]
target = 0
```

After sorting:

```text
[-2, -1, 0, 0, 1, 2]
```

Valid quadruplets:

```text
[-2, -1, 1, 2]
[-2,  0, 0, 2]
[-1,  0, 0, 1]
```

All of them have sum `0`.

---

# ⭐ Core Concept

This problem is basically an extension of **3Sum**.

### 3Sum

```text
Fix 1 element
      ↓
Two Pointers
      ↓
Find remaining 2 elements
```

### 4Sum

```text
Fix 2 elements
      ↓
Two Pointers
      ↓
Find remaining 2 elements
```

So the pattern is:

```text
Sort
  ↓
Fix i
  ↓
Fix j
  ↓
Two Pointers (left, right)
  ↓
Find quadruplet
```

---

# Why Do We Sort?

We first do:

```cpp
sort(nums.begin(), nums.end());
```

Example:

```text
Before:
[1, 0, -1, 0, -2, 2]

After:
[-2, -1, 0, 0, 1, 2]
```

Sorting helps us:

1. Use two pointers.
2. Skip duplicates easily.
3. Decide whether to move `left` or `right`.

---

# ⭐ Main Idea

We need:

```text
nums[i] + nums[j] + nums[left] + nums[right] = target
```

Rearrange:

```text
nums[left] + nums[right]
=
target - nums[i] - nums[j]
```

So after fixing `i` and `j`, the problem becomes:

> Find a pair whose sum is equal to `target - nums[i] - nums[j]`.

This is the same **Two Sum using two pointers** pattern.

---

# Code

```cpp
class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> res;

        for(int i = 0; i < n - 3; i++) {
            if(i > 0 && nums[i] == nums[i-1]) 
            continue; // skip duplicate i

            for(int j = i + 1; j < n - 2; j++) {
                if(j > i+1 && nums[j] == nums[j-1]) 
                continue; // skip duplicate j

                long long ans = (long long)target - nums[i] - nums[j];
                int left = j + 1, right = n - 1;

                while(left < right) {
                    long long sum = nums[left] + nums[right];

                    if(sum == ans) {
                        res.push_back({nums[i], nums[j], nums[left], nums[right]});

                        // skip duplicates
                        while(left < right && nums[left] == nums[left+1]) 
                        left++;

                        while(left < right && nums[right] == nums[right-1]) 
                        right--;

                        left++;
                        right--;
                    }
                    else if(sum < ans){
                        left++;
                    } 
                    else{
                        right--;

                    } 
                }
            }
        }
        return res;
    }
};

```

---

# Code Explanation

## 1. Sort

```cpp
sort(nums.begin(), nums.end());
```

Now array is sorted.

```text
[-2, -1, 0, 0, 1, 2]
```

---

## 2. First Loop - `i`

```cpp
for(int i = 0; i < n - 3; i++)
```

`i` fixes the **first element**.

Diagram:

```text
 i
 ↓
[-2, -1, 0, 0, 1, 2]
```

We stop at `n-3` because we still need **3 elements** after `i`.

---

## 3. Skip Duplicate `i`

```cpp
if(i > 0 && nums[i] == nums[i - 1])
    continue;
```

Suppose:

```text
[-2, -2, -1, 0, 1]
 ↑   ↑
```

Both `-2` ko first element banane se same quadruplets repeat ho sakte hain.

So second `-2` skip kar dete hain.

---

# 4. Second Loop - `j`

```cpp
for(int j = i + 1; j < n - 2; j++)
```

Now we fix the **second element**.

```text
 i   j
 ↓   ↓
[-2, -1, 0, 0, 1, 2]
```

We need two more elements after `j`.

---

## Skip Duplicate `j`

```cpp
if(j > i + 1 && nums[j] == nums[j - 1])
    continue;
```

Suppose:

```text
[-2, 0, 0, 1, 2]
     ↑  ↑
```

Same `j` value se duplicate quadruplets ban sakte hain.

So duplicate `j` skip karte hain.

### Why `j > i + 1`?

Because `j = i + 1` first time hai.

Usko skip nahi karna.

---

# 5. Calculate Required Pair Sum

```cpp
long long ans =
    (long long)target - nums[i] - nums[j];
```

Original equation:

```text
nums[i] + nums[j] + nums[left] + nums[right] = target
```

Therefore:

```text
nums[left] + nums[right]
=
target - nums[i] - nums[j]
```

### Example

```text
target = 0
nums[i] = -2
nums[j] = -1
```

Then:

```text
ans = 0 - (-2) - (-1)
    = 3
```

Now we need:

```text
nums[left] + nums[right] = 3
```

---

# 6. Initialize Two Pointers

```cpp
int left = j + 1;
int right = n - 1;
```

Diagram:

```text
 i   j   left              right
 ↓   ↓    ↓                  ↓
[-2, -1, 0, 0, 1, 2]
```

Now we search for the required pair.

---

# 7. Calculate Pair Sum

```cpp
long long sum = nums[left] + nums[right];
```

Compare:

```text
sum
vs
ans
```

---

# 8. If `sum == ans`

```cpp
if(sum == ans)
```

We found:

```text
nums[i] + nums[j] + nums[left] + nums[right]
= target
```

So add it:

```cpp
res.push_back({
    nums[i],
    nums[j],
    nums[left],
    nums[right]
});
```

---

# 9. Skip Duplicate `left`

```cpp
while(left < right &&
      nums[left] == nums[left + 1])
    left++;
```

Suppose:

```text
[-2, -1, 0, 0, 1, 2]
          ↑  ↑
        left
```

Both `0` same hain.

Same quadruplet dobara generate na ho, isliye duplicate `0` skip karte hain.

---

# 10. Skip Duplicate `right`

```cpp
while(left < right &&
      nums[right] == nums[right - 1])
    right--;
```

Same reason:

> Duplicate quadruplets avoid karne ke liye.

---

# 11. Move Both Pointers

After finding a valid pair:

```cpp
left++;
right--;
```

Why?

Current pair already use ho gaya.

Now next possible pair check karna hai.

---

# 12. If `sum < ans`

```cpp
else if(sum < ans)
    left++;
```

Array sorted hai.

If:

```text
sum is too small
```

we need a **larger value**.

So:

```text
left → right
```

Move `left++`.

---

# 13. If `sum > ans`

```cpp
else
    right--;
```

Sum too large hai.

We need a smaller value.

So:

```text
right ← left
```

Move `right--`.

---

# Dry Run

Let's take:

```text
nums = [1, 0, -1, 0, -2, 2]
target = 0
```

After sorting:

```text
[-2, -1, 0, 0, 1, 2]
```

Indices:

```text
 0   1   2   3   4   5
[-2, -1,  0,  0,  1,  2]
```

---

## Step 1: `i = 0`

```text
nums[i] = -2
```

Now:

```text
i
↓
[-2, -1, 0, 0, 1, 2]
```

---

## `j = 1`

```text
nums[j] = -1
```

Required pair:

```text
ans = target - nums[i] - nums[j]

    = 0 - (-2) - (-1)

    = 3
```

So we need:

```text
nums[left] + nums[right] = 3
```

Initial:

```text
left = 2
right = 5
```

```text
[-2, -1, 0, 0, 1, 2]
          ↑           ↑
        left        right
```

Pair sum:

```text
0 + 2 = 2
```

Since:

```text
2 < 3
```

move `left`:

```text
left = 3
```

Now:

```text
0 + 2 = 2
```

Again:

```text
2 < 3
```

Move:

```text
left = 4
```

Now:

```text
1 + 2 = 3
```

Found!

Therefore:

```text
[-2, -1, 1, 2]
```

Add to answer.

---

## `j = 2`

```text
nums[j] = 0
```

Required pair:

```text
ans = 0 - (-2) - 0
    = 2
```

Initial:

```text
left = 3
right = 5
```

```text
0 + 2 = 2
```

Found!

Quadruplet:

```text
[-2, 0, 0, 2]
```

Add it.

Then:

```text
left++;
right--;
```

---

## `j = 3`

Here:

```text
nums[j] = 0
```

But previous `j` was also `0`.

```cpp
if(j > i + 1 && nums[j] == nums[j - 1])
    continue;
```

So:

```text
j = 3 → skip
```

This prevents duplicate:

```text
[-2, 0, 0, 2]
```

---

# Step 2: `i = 1`

```text
nums[i] = -1
```

```text
[-2, -1, 0, 0, 1, 2]
     ↑
     i
```

### `j = 2`

```text
nums[j] = 0
```

Required pair:

```text
ans = 0 - (-1) - 0
    = 1
```

Now:

```text
left = 3
right = 5
```

Pair:

```text
0 + 2 = 2
```

Too large:

```text
2 > 1
```

So:

```text
right--
```

Now:

```text
left = 3
right = 4
```

Pair:

```text
0 + 1 = 1
```

Found!

Quadruplet:

```text
[-1, 0, 0, 1]
```

Add it.

---

# Final Answer

```text
[
    [-2, -1, 1, 2],
    [-2,  0, 0, 2],
    [-1,  0, 0, 1]
]
```

---

# ⭐ Duplicate Handling

4Sum mein **4 levels par duplicate issue** ho sakta hai, but our code mainly handles:

```text
i duplicates
j duplicates
left duplicates
right duplicates
```

### `i`

```cpp
if(i > 0 && nums[i] == nums[i-1])
    continue;
```

### `j`

```cpp
if(j > i+1 && nums[j] == nums[j-1])
    continue;
```

### `left`

```cpp
while(left < right &&
      nums[left] == nums[left+1])
    left++;
```

### `right`

```cpp
while(left < right &&
      nums[right] == nums[right-1])
    right--;
```

### Golden Rule ⭐

> **Sort karo → fixed elements ke duplicates skip karo → valid pair milne ke baad left/right duplicates skip karo.**

---

# Why `long long`?

Code mein:

```cpp
long long ans
long long sum
```

use kiya hai.

Because `target`, `nums[i]`, etc. ke operations mein integer overflow ka risk ho sakta hai.

Especially:

```cpp
target - nums[i] - nums[j]
```

and:

```cpp
nums[left] + nums[right]
```

So safe side ke liye `long long` use karna better hai.

---

# 3Sum vs 4Sum Pattern

### 3Sum

```text
        i
        ↓
[ -2, -1, 0, 1, 2 ]
       ↓       ↓
     left    right
```

```text
1 fixed element
+
2 pointers
```

### 4Sum

```text
        i    j
        ↓    ↓
[ -2, -1, 0, 0, 1, 2 ]
              ↑     ↑
            left   right
```

```text
2 fixed elements
+
2 pointers
```

### General Pattern

```text
2Sum → Two Pointers
3Sum → 1 Loop + Two Pointers
4Sum → 2 Loops + Two Pointers
```

---

# Complexity

### Time Complexity

Sorting:

```text
O(n log n)
```

Two nested loops + two pointers:

```text
O(n³)
```

Overall:

```text
O(n³)
```

### Space Complexity

Ignoring output:

```text
O(1)
```

because only pointers and variables are used.
