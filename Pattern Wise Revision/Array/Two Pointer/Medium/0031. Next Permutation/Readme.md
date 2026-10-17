# 📝 LeetCode 31 - Next Permutation

**Problem Links:**

* [LeetCode 31 — Next Permutation](https://leetcode.com/problems/next-permutation/)
* [GFG — Next Permutation](https://www.geeksforgeeks.org/problems/next-permutation5226/1)

# 📌 Problem Statement

Given an array of integers `nums`, rearrange the numbers into the **next lexicographically greater permutation** of numbers.

If such an arrangement is not possible, rearrange it as the lowest possible order (ascending order).

The rearrangement must be done **in-place**, using only constant extra memory.

### Examples

**Example 1**

```text
Input:  nums = [1, 2, 3]
Output: [1, 3, 2]
```

**Example 2**

```text
Input:  nums = [3, 2, 1]
Output: [1, 2, 3]
```

**Example 3**

```text
Input:  nums = [1, 1, 5]
Output: [1, 5, 1]
```

---

# 🧠 Core Concept

We use **three steps** to find the next permutation:

1. Find the **pivot**.
2. Swap the pivot with the rightmost element greater than it.
3. Reverse the portion after the pivot.

### What is a Pivot?

The pivot is the first element from the right that is smaller than the element immediately after it.

```text
nums = [1, 3, 5, 4, 2]
            ↑
           Pivot
```

Here, `3` is the pivot because `3 < 5`.

We search from right to left because the next permutation should be the smallest possible number greater than the current permutation.

---

## 💻 C++ Solution

Your approach using **pivot + two pointers** is correct.

```cpp
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size();
        int pivot = -1;

        // Step 1: Find the pivot element
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] < nums[i + 1]) {
                pivot = i;
                break;
            }
        }

        // If no pivot exists, reverse the entire array
        if (pivot == -1) {
            reverse(nums.begin(), nums.end());
            return;
        }

        // Step 2: Find the rightmost element greater than pivot
        for (int i = n - 1; i > pivot; i--) {
            if (nums[i] > nums[pivot]) {
                swap(nums[i], nums[pivot]);
                break;
            }
        }

        // Step 3: Reverse the suffix after the pivot
        int i = pivot + 1;
        int j = n - 1;

        while (i < j) {
            swap(nums[i], nums[j]);
            i++;
            j--;
        }
    }
};
```

---

# 🔍 Step-by-Step Explanation

### Step 1: Find the Pivot

```cpp
int pivot = -1;

for (int i = n - 2; i >= 0; i--) {
    if (nums[i] < nums[i + 1]) {
        pivot = i;
        break;
    }
}
```

* Start from the second-last element.
* Move from right to left.
* Find the first element smaller than its next element.
* Store its index in `pivot`.

**Why start from the right?**

The suffix after the pivot is in descending order. We want to change the rightmost possible position to get the next greater permutation.

### Step 2: Handle the No-Pivot Case

```cpp
if (pivot == -1) {
    reverse(nums.begin(), nums.end());
    return;
}
```

If no pivot exists, the entire array is in descending order.

For example:

```text
[3, 2, 1]
```

This is the largest possible permutation.

Reversing it gives the smallest permutation:

```text
[1, 2, 3]
```

### Step 3: Swap the Pivot

```cpp
for (int i = n - 1; i > pivot; i--) {
    if (nums[i] > nums[pivot]) {
        swap(nums[i], nums[pivot]);
        break;
    }
}
```

Find the rightmost element greater than the pivot and swap them.

Because the suffix is in descending order, the first element greater than the pivot encountered from the right is the **smallest element greater than the pivot**.

### Step 4: Reverse the Suffix

```cpp
int i = pivot + 1;
int j = n - 1;

while (i < j) {
    swap(nums[i], nums[j]);
    i++;
    j--;
}
```

After swapping the pivot, reverse all elements after it.

This makes the suffix ascending, giving the smallest possible permutation greater than the original one.

---

# Dry Run

Consider:

```text
nums = [1, 3, 5, 4, 2]
```

### Step 1: Find the Pivot

Traverse from right to left.

| `i` | `nums[i]` | `nums[i+1]` | Condition | Result |
| --: | --------: | ----------: | --------- | ------ |
|   3 |         4 |           2 | `4 < 2`   | False  |
|   2 |         5 |           4 | `5 < 4`   | False  |
|   1 |         3 |           5 | `3 < 5`   | True   |

Therefore:

```text
pivot = 1
nums[pivot] = 3
```

Array:

```text
[1, 3, 5, 4, 2]
    ↑
  Pivot
```

### Step 2: Find the Rightmost Greater Element

Traverse from the end.

| Index | Element | Condition `nums[i] > 3` |
| ----: | ------: | ----------------------- |
|     4 |       2 | False                   |
|     3 |       4 | True                    |

Swap `3` and `4`.

Before swapping:

```text
[1, 3, 5, 4, 2]
```

After swapping:

```text
[1, 4, 5, 3, 2]
```

### Step 3: Reverse the Suffix

The suffix starts at `pivot + 1`, which is index `2`.

```text
Before reversing:

[1, 4 | 5, 3, 2]
        ↑     ↑
        i     j
```

Swap `5` and `2`:

```text
[1, 4, 2, 3, 5]
```

Now `i` and `j` meet/cross, so stop.

**Final Answer:**

```text
[1, 4, 2, 3, 5]
```

This is the next permutation.

---

## 🎯 Another Important Example

```text
Input: [1, 2, 3]
```

**Step 1 — Pivot:** `2`, because `2 < 3`.

**Step 2 — Swap:** Swap `2` and `3`.

```text
[1, 3, 2]
```

**Step 3 — Reverse the suffix:** The suffix contains only `2`, so no change is needed.

```text
Output: [1, 3, 2]
```

---

## ⏱️ Time and Space Complexity

**Time Complexity: `O(n)`**

* Finding the pivot takes at most `O(n)`.
* Finding the element to swap takes at most `O(n)`.
* Reversing the suffix takes at most `O(n)`.

Therefore, total time complexity is **`O(n)`**.

**Auxiliary Space Complexity: `O(1)`**

The array is modified in-place. Only a few variables are used.

---

## 🔑 Pattern Recognition

Whenever a problem asks for the **next greater permutation**, remember this pattern:

```text
1. Find the pivot from right to left.
2. If no pivot exists, reverse the entire array.
3. Find the rightmost element greater than the pivot.
4. Swap the pivot and that element.
5. Reverse the suffix after the pivot.
```
