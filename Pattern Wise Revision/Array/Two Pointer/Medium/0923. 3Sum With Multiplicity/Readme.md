
# 📝 LeetCode 923 - 3Sum With Multiplicity

### LeetCode Link

[3Sum With Multiplicity](https://leetcode.com/problems/3sum-with-multiplicity/)

### GFG Link

**No exact GFG equivalent** was found for this problem.


---

# Problem Statement

You are given an integer array `arr` and an integer `target`.

You have to find the **number of index triplets** `(i, j, k)` such that:

```text
i < j < k
```

and

```text
arr[i] + arr[j] + arr[k] == target
```

### Important ⭐

Here, **duplicate values are counted separately** because we are counting **different index combinations**.

For example:

```text
arr = [1, 1, 1, 2, 2]
target = 4
```

Possible triplets are:

```text
1 + 1 + 2 = 4
```

There are:

* 3 choices for `1`
* 2 choices for `2`

So total:

```text
3 × 2 = 6
```

Answer = **6**

---

# Core Concept

This problem is based on:

```text
Sorting
   ↓
Fix one element
   ↓
Two Pointers
   ↓
Handle duplicates using frequency
```

This looks similar to **3Sum**, but there is one **very important difference**.

### Normal 3Sum

We usually want **unique triplets**.

So we skip duplicates:

```cpp
if(nums[i] == nums[i-1])
    continue;
```

### 3Sum With Multiplicity

We **cannot skip duplicates** because different indices count as different combinations.

Instead, we count how many times the same value occurs.

---

# Approach

## First sort the array.

Example:

```text
arr = [1, 2, 1, 2, 2]

After sorting:

[1, 1, 2, 2, 2]
```

Now:

```text
i = fixed element
left = i + 1
right = n - 1
```

We calculate:

```text
arr[i] + arr[left] + arr[right]
```

There are 3 cases.

---

## Case 1: Current Sum < Target

```cpp
if(currSum < target)
    left++;
```

Because the array is sorted.

If the sum is too small, we need a **larger value**.

So:

```text
left → right
```

Move `left` forward.

---

## Case 2: Current Sum > Target

```cpp
else if(currSum > target)
    right--;
```

Sum is too large.

We need a **smaller value**.

So:

```text
right ← left
```

Move `right` backward.

---

# Case 3: Current Sum == Target ⭐

This is the important part.

Suppose:

```text
arr = [1, 1, 1, 2, 2, 2]
```

and:

```text
target = 5
```

Suppose:

```text
i = 0
left = 1
right = 5
```

Then:

```text
1 + 1 + 2 = 4
```

Not target.

But suppose:

```text
1 + 2 + 2 = 5
```

Now we found a valid combination.

We have to count **all possible index combinations**.

There are two situations.

---

## ⭐ Duplicate Handling in 3Sum With Multiplicity

### Situation 1: `arr[left] != arr[right]`

Example:

```text
arr = [0, 2, 2, 2, 3, 3]

target = 5
arr[i] = 0
```

We need:

```text
arr[left] + arr[right] = target - arr[i]

                       = 5 - 0
                       = 5
```

So:

```text
2 + 3 = 5 ✅
```

Suppose:

```text
2 appears 3 times
3 appears 2 times
```

Then:

```text
leftCount  = 3
rightCount = 2
```

Number of combinations:

```text
3 × 2 = 6
```

So:

```cpp
ans += leftCount * rightCount;
```

**Reason:** Different values hain, isliye har `2` ko har `3` ke saath pair kar sakte hain.

---

### Situation 2: `arr[left] == arr[right]`

Example:

```text
arr = [1, 2, 2, 2, 2, 2]

target = 5
arr[i] = 1
```

We need:

```text
arr[left] + arr[right] = target - arr[i]

                       = 5 - 1
                       = 4
```

So:

```text
2 + 2 = 4 ✅
```

Here:

```text
arr[left] == arr[right] == 2
```

There are **5 twos**, and we need to choose **any 2 indices**.

Therefore:

```text
5C2 = 5 × 4 / 2 = 10
```

Code:

```cpp
long long count = right - left + 1;

ans += count * (count - 1) / 2;
```

**Reason:** Same value hai, isliye 5 available indices me se koi bhi 2 indices choose karne hain.


---

# Code

```cpp
class Solution {
public:
    int threeSumMulti(vector<int>& arr, int target) {

        sort(arr.begin(), arr.end());

        int n = arr.size();

        long long ans = 0;
        int MOD = 1000000007;

        for(int i = 0; i < n - 2; i++) {

            int left = i + 1;
            int right = n - 1;

            while(left < right) {

                long long currSum =
                    (long long)arr[i] + arr[left] + arr[right];

                // Sum is smaller
                if(currSum < target) {
                    left++;
                }

                // Sum is larger
                else if(currSum > target) {
                    right--;
                }

                // Sum is equal
                else {

                    // Different values
                    if(arr[left] != arr[right]) {

                        long long leftCount = 1;
                        long long rightCount = 1;

                        // Count same values from left
                        while(left + 1 < right &&
                              arr[left] == arr[left + 1]) {

                            leftCount++;
                            left++;
                        }

                        // Count same values from right
                        while(right - 1 > left &&
                              arr[right] == arr[right - 1]) {

                            rightCount++;
                            right--;
                        }

                        ans += leftCount * rightCount;
                    }

                    // Same values
                    else {

                        long long count = right - left + 1;

                        ans += count * (count - 1) / 2;

                        break;
                    }

                    left++;
                    right--;
                }
            }
        }

        return ans % MOD;
    }
};
```

---

# Code Explanation

## 1. Sort the array

```cpp
sort(arr.begin(), arr.end());
```

Sorting is important because it allows us to use the **two-pointer technique**.

Example:

```text
Before:
[1, 2, 1, 2, 3]

After:
[1, 1, 2, 2, 3]
```

Now moving `left` increases the value and moving `right` decreases the value.

---

## 2. Fix `i`

```cpp
for(int i = 0; i < n - 2; i++)
```

We fix one element:

```text
arr[i]
```

Then find two more elements using:

```text
left
right
```

Diagram:

```text
i       left             right
↓        ↓                 ↓
[1, 1, 2, 2, 3, 3, 4]
```

---

## 3. Calculate current sum

```cpp
long long currSum =
    (long long)arr[i] + arr[left] + arr[right];
```

We calculate:

```text
arr[i] + arr[left] + arr[right]
```

`long long` is used to safely handle larger sums/counts.

---

# Detailed Dry Run

Let's take:

```text
arr = [1, 1, 1, 2, 2]
target = 4
```

After sorting:

```text
[1, 1, 1, 2, 2]
```

Indices:

```text
 0  1  2  3  4
[1, 1, 1, 2, 2]
 ↑  ↑        ↑
 i left     right
```

---

## Step 1: `i = 0`

```text
arr[i] = 1
left = 1
right = 4
```

Current:

```text
1 + 1 + 2 = 4
```

Target:

```text
4
```

So:

```text
currSum == target
```

---

### Check duplicates

```cpp
if(arr[left] != arr[right])
```

Here:

```text
arr[left] = 1
arr[right] = 2
```

They are different.

So we count frequencies.

### Count left side

Starting from:

```text
left = 1
```

Values:

```text
index: 1  2
value: 1  1
```

So:

```text
leftCount = 2
```

---

### Count right side

Starting from:

```text
right = 4
```

Values:

```text
index: 4  3
value: 2  2
```

So:

```text
rightCount = 2
```

Therefore:

```text
ways = leftCount × rightCount
     = 2 × 2
     = 4
```

So:

```cpp
ans += 4;
```

Now:

```text
ans = 4
```

Then:

```cpp
left++;
right--;
```

After counting duplicates:

```text
left = 3
right = 2
```

Now:

```text
left > right
```

So this `i` ends.

---

# Why Answer Is 6, Not 4?

This is a very important point.

We fixed:

```text
i = 0
```

So we counted combinations where the **first `1`** is at index `0`.

These are 4 combinations:

```text
(0,1,3)
(0,1,4)
(0,2,3)
(0,2,4)
```

Now the outer loop moves:

```text
i = 1
```

Array:

```text
[1, 1, 1, 2, 2]
    ↑
    i
```

Again:

```text
1 + 1 + 2 = 4
```

Now:

```text
left = 2
right = 4
```

We have:

```text
arr[left] = 1
arr[right] = 2
```

So:

```text
leftCount = 1
rightCount = 2
```

Ways:

```text
1 × 2 = 2
```

Therefore:

```text
ans = 4 + 2
    = 6
```

Final answer:

```text
6
```

---

# Visual Understanding

There are:

```text
3 ones
```

and:

```text
2 twos
```

We need:

```text
1 + 1 + 2 = 4
```

Choose:

```text
2 ones from 3
```

and:

```text
1 two from 2
```

So mathematically:

```text
3C2 × 2C1
```

```text
= 3 × 2
= 6
```

The two-pointer solution calculates these combinations efficiently.

---

# Important Special Case: `left == right` Value

Consider:

```text
arr = [1, 2, 2, 2, 2]
target = 5
```

For:

```text
i = 0
```

we need:

```text
2 + 2
```

So:

```text
1 + 2 + 2 = 5
```

Now:

```text
left = 1
right = 4
```

and:

```text
arr[left] == arr[right] == 2
```

There are:

```text
4 twos
```

We need to choose any 2.

Therefore:

```text
4C2
```

```text
= 4 × 3 / 2
= 6
```

Code:

```cpp
long long count = right - left + 1;

ans += count * (count - 1) / 2;
```

Then:

```cpp
break;
```

Why break?

Because all elements from `left` to `right` are the same, so there is no need to continue searching for another pair for this `i`.

---

# Why We Don't Skip Duplicate `i`

In normal 3Sum, we often write:

```cpp
if(i > 0 && arr[i] == arr[i - 1])
    continue;
```

But **DO NOT do this here.**

Suppose:

```text
[1, 1, 1, 2, 2]
```

The three `1`s represent different indices:

```text
index 0 → 1
index 1 → 1
index 2 → 1
```

Each can participate in different index combinations.

Therefore, every `i` matters.

---

# Difference: 3Sum vs 3Sum With Multiplicity

| Normal 3Sum                           | 3Sum With Multiplicity                          |
| ------------------------------------- | ----------------------------------------------- |
| Unique triplets                       | Count index combinations                        |
| Skip duplicates                       | Don't skip duplicates                           |
| `{1,1,2}` counted once                | Different index combinations counted separately |
| Usually `vector<vector<int>>`         | Usually integer count                           |
| Duplicate handling removes duplicates | Duplicate handling calculates frequency         |

### Remember ⭐

```text
3Sum → avoid duplicate triplets

3Sum With Multiplicity → count duplicate index combinations
```

---

# Why `leftCount × rightCount`?

Suppose:

```text
left value = 2
```

appears:

```text
3 times
```

and:

```text
right value = 3
```

appears:

```text
2 times
```

Every `2` can pair with every `3`.

Therefore:

```text
3 × 2 = 6
```

General rule:

```text
different values
        ↓
count left × count right
```

---

# Why `count × (count - 1) / 2`?

When:

```text
arr[left] == arr[right]
```

all values are the same.

If there are `count` elements and we need to choose 2:

```text
C(count, 2)
```

Formula:

```text
count × (count - 1)
--------------------
         2
```

Example:

```text
count = 5

5 × 4 / 2 = 10
```

---

# Complexity

### Time Complexity

Sorting:

```text
O(n log n)
```

Two-pointer traversal for every `i`:

```text
O(n²)
```

Overall:

```text
O(n²)
```

### Space Complexity

Ignoring the output/count storage:

```text
O(1)
```

because we only use variables and pointers.

---

# Pattern Recognition ⭐

Whenever you see:

> Find/count triplets whose sum equals a target.

Think:

```text
Sort
  ↓
Fix one element
  ↓
Two pointers
  ↓
Compare sum with target
```

For this particular problem, add:

```text
Duplicate values
      ↓
Count frequencies
      ↓
Calculate combinations
```

---

# Quick Revision Notes

```text
1. Sort the array.

2. Fix arr[i].

3. left = i + 1
   right = n - 1

4. Calculate:
   arr[i] + arr[left] + arr[right]

5. If sum < target:
   left++

6. If sum > target:
   right--

7. If sum == target:

   If arr[left] != arr[right]:
       count left duplicates
       count right duplicates
       ans += leftCount * rightCount

   If arr[left] == arr[right]:
       count = right - left + 1
       ans += count * (count - 1) / 2
       break

8. Do NOT skip duplicate i.

9. Return ans % 1e9+7.
```

## 🧠 One-Line Interview Trick

> **“3Sum With Multiplicity mein duplicates skip nahi karne; valid pair milne par different values ki frequencies multiply karo, aur same values ke liye nC2 use karo.”**
