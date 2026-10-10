# 📝 LeetCode 532 — K-diff Pairs in an Array

### LeetCode Link

[532. K-diff Pairs in an Array](https://leetcode.com/problems/k-diff-pairs-in-an-array/)

### GFG Link

[Count Distinct Pairs with Difference K](https://www.geeksforgeeks.org/problems/count-distinct-pairs-with-difference-k1233/1)


---

# Problem Statement

Given an integer array `nums` and an integer `k`, find the number of **unique pairs** `(nums[i], nums[j])` such that:

* `i != j`
* `|nums[i] - nums[j]| == k`

A pair is unique based on its values, not its indices.

### Example

```text
Input:
nums = [3, 1, 4, 1, 5]
k = 2

Output:
2
```

Explanation:

The unique pairs are:

```text
(1, 3) → |1 - 3| = 2
(3, 5) → |3 - 5| = 2
```

Therefore:

```text
Answer = 2
```

**Important:** Even if a pair appears at multiple indices, count it only once.

---

# Core Concept ⭐

**Pattern: Sorting + Two Pointers + Duplicate Handling**

Your approach:

```text
Sort the array
      ↓
Initialize start = 0, end = 1
      ↓
Calculate nums[end] - nums[start]
      ↓
 ┌──────────────┬──────────────┐
 │ Difference<k │ Difference>k │
 ↓              ↓
Move end++      Move start++
      ↓
Difference == k?
      ↓
Count pair
      ↓
Skip duplicates
```

### Why sort the array?

After sorting, the values are in increasing order.

```text
nums = [1, 1, 3, 4, 5]
```

Now:

* Moving `end` right generally increases the difference.
* Moving `start` right generally decreases the difference.

This allows us to find pairs efficiently using two pointers.

---

#  C++ Solution

```cpp
class Solution {
public:
    int findPairs(vector<int>& nums, int k) {

        if (k < 0)
            return 0;

        int n = nums.size();
        sort(nums.begin(), nums.end());

        int start = 0, end = 1;
        int count = 0;

        while (start < n && end < n) {

            if (start != end &&
                nums[end] - nums[start] == k) {

                count++;

                int a = nums[start];
                int b = nums[end];

                // Skip duplicates of both values
                while (start < n && nums[start] == a)
                    start++;

                while (end < n && nums[end] == b)
                    end++;
            }
            else if (nums[end] - nums[start] < k) {
                end++;
            }
            else {
                start++;
            }
        }

        return count;
    }
};
```

---

# Code Explanation

## Step 1: Handle Negative `k`

```cpp
if (k < 0)
    return 0;
```

The absolute difference between two integers cannot be negative.

For example:

```text
|3 - 1| = 2
```

Therefore, if `k < 0`, no valid pair exists.


## Step 2: Sort the Array

```cpp
sort(nums.begin(), nums.end());
```

Example:

```text
Before: [3, 1, 4, 1, 5]

After:  [1, 1, 3, 4, 5]
```

Sorting makes the two-pointer technique possible.


## Step 3: Initialize Two Pointers

```cpp
int start = 0, end = 1;
int count = 0;
```

* `start`: Points to the first element of the candidate pair.
* `end`: Points to the second element.
* `count`: Stores the number of unique pairs.

Initially:

```text
Index:  0  1  2  3  4
Array: [1, 1, 3, 4, 5]
        ↑  ↑
      start end
```

We begin with `end = 1` so both pointers initially point to different indices.


## Step 4: Find the Difference

```cpp
nums[end] - nums[start]
```

Because the array is sorted, we don't need the absolute value.

For example:

```text
nums[start] = 1
nums[end]   = 3

Difference = 3 - 1 = 2
```

Now compare the difference with `k`.

### Case 1: Difference equals `k`

```cpp
if (start != end && nums[end] - nums[start] == k)
```

We found a valid pair.

```cpp
count++;
```

However, duplicate pairs must not be counted again.

Therefore, save both values:

```cpp
int a = nums[start];
int b = nums[end];
```

Then skip their duplicates.

```cpp
while (start < n && nums[start] == a)
    start++;

while (end < n && nums[end] == b)
    end++;
```

**Why?** Suppose the array contains three `1`s and two `3`s. The value-pair `(1,3)` should contribute only `1` to the answer, regardless of how many times those values occur.

### Case 2: Difference is smaller than `k`

```cpp
else if (nums[end] - nums[start] < k) {
    end++;
}
```

The difference is too small, so move `end` forward to try a larger value.

```text
[1, 1, 3, 4, 5]
 ↑  ↑
start end

Difference = 1 - 1 = 0

Move end forward.
```

### Case 3: Difference is greater than `k`

```cpp
else {
    start++;
}
```

The difference is too large, so move `start` forward to try a larger starting value.

Because `end` is already ahead, this generally reduces the difference.

---

# Dry Run

Consider:

```text
nums = [3, 1, 4, 1, 5]
k = 2
```

After sorting:

```text
Index:  0  1  2  3  4
nums:  [1, 1, 3, 4, 5]
```

Initially:

```text
start = 0
end   = 1
count = 0
```

### Iteration 1

```text
Array: [1, 1, 3, 4, 5]
        ↑  ↑
      start end
```

Calculate:

```text
Difference = 1 - 1 = 0
```

Since:

```text
0 < k
```

Move:

```cpp
end++;
```

Now:

```text
start = 0
end   = 2
```

### Iteration 2

```text
Array: [1, 1, 3, 4, 5]
        ↑     ↑
      start  end
```

Calculate:

```text
Difference = 3 - 1 = 2
```

Since:

```text
Difference == k
```

We found:

```text
(1, 3)
```

Update:

```text
count = 1
```

Save the values:

```cpp
a = 1;
b = 3;
```

Skip duplicate `1`s:

```text
Array: [1, 1, 3, 4, 5]
              ↑
            start
```

`start` moves to index `2`.

Skip duplicate `3`s:

There are no more `3`s, so `end` moves to index `3`.

Now:

```text
start = 2
end   = 3
count = 1
```

### Iteration 3

```text
Array: [1, 1, 3, 4, 5]
              ↑  ↑
            start end
```

Calculate:

```text
Difference = 4 - 3 = 1
```

Since:

```text
1 < k
```

Move:

```cpp
end++;
```

Now:

```text
start = 2
end   = 4
```

### Iteration 4

```text
Array: [1, 1, 3, 4, 5]
              ↑     ↑
            start  end
```

Calculate:

```text
Difference = 5 - 3 = 2
```

We found:

```text
(3, 5)
```

Update:

```text
count = 2
```

Skip duplicates of `3` and `5`.

Now:

```text
start = 3
end   = 5
```

Since `end == n`, the loop terminates.

### Final Answer

```text
count = 2
```

Output:

```text
2
```

---

#  Why Is Skipping Duplicates Necessary?

Consider:

```text
nums = [1, 1, 1, 2, 2]
k = 1
```

Sorted array:

```text
[1, 1, 1, 2, 2]
```

The only unique pair is:

```text
(1, 2)
```

Even though there are several possible index combinations, all of them represent the same value-pair.

Therefore:

```text
Answer = 1
```

Your code handles this by moving `start` past all occurrences of `1` and `end` past all occurrences of `2` after counting the pair.

---

# Important Edge Case: `k = 0`

When `k = 0`, the two values must be equal.

Example:

```text
nums = [1, 1, 2, 2, 3]
k = 0
```

Unique pairs:

```text
(1, 1)
(2, 2)
```

Answer:

```text
2
```

Your duplicate-skipping approach handles this case as well: after finding `(1,1)`, it skips all occurrences of `1`, and then does the same for `(2,2)`.

**Important:** `start != end` checks that the pair uses different indices, even when both values are equal.

---

# Complexity Analysis

Let `n` be the number of elements.

**Time Complexity: `O(n log n)`**

* Sorting: `O(n log n)`
* Two-pointer traversal and duplicate skipping: `O(n)`

Total: **`O(n log n)`**

**Space Complexity: `O(1)` auxiliary space**, excluding the space used internally by the sorting implementation.

---

# Pattern Recognition ⭐

When a problem asks you to:

* Find pairs with a given difference.
* Count unique pairs.
* Avoid duplicate pairs.
* Work with a sorted array.

Think:

```text
Sorting
   +
Two Pointers
   +
Duplicate Handling
```
