# 📝 LeetCode 4125 – Find the Mirror Exception

### LeetCode Link
[4125. Find the Mirror Exception](https://leetcode.com/problems/find-the-mirror-exception/)

### GFG Link
There is no exact GFG equivalent of this problem.

---

# Problem Statement

You are given an integer array `nums`.

An integer in `nums` is called a **Mirror Exception** if reversing its digits (ignoring leading zeros) produces an integer that does not exist in the original array.

Return the Mirror Exception. If no such integer exists, return `-1`.

**Important:** There can be at most one distinct Mirror Exception, even if it appears multiple times.

---

# Understanding the Question with Examples

### Example 1

**Input:**
```cpp
nums = [19, 18, 18, 18, 91];
```

We need to reverse each distinct number and check whether its reverse exists in the array.

**First: Number 18**

```text
18 → 81
```

Is `81` present in the array?

```text
[19, 18, 18, 18, 91]
```

No. Therefore, `18` is a Mirror Exception.

**Second: Number 19**

```text
19 → 91
```

`91` is present in the array.

**Third: Number 91**

```text
91 → 19
```

`19` is present in the array.

Therefore:

**Output:**
```cpp
18
```

### Example 2

Suppose:

```cpp
nums = [12, 21, 34, 43];
```

Check each number:

| Number | Reverse | Present? |
|---|---|---|
| 12 | 21 | Yes |
| 21 | 12 | Yes |
| 34 | 43 | Yes |
| 43 | 34 | Yes |

Every reversed number exists in the array.

**Output:**
```cpp
-1
```

---

# Core Concept ⭐

**Sorting + Binary Search + Number Reversal**

We need to perform three main tasks:

1. Sort the array.
2. Reverse each distinct number.
3. Search whether the reversed number exists using binary search.

### Why do we sort the array?

Binary search works only on a sorted array.

```cpp
sort(nums.begin(), nums.end());
```

For example:

```text
Original: [19, 18, 18, 18, 91]

Sorted:   [18, 18, 18, 19, 91]
```

### How do we skip duplicates?

```cpp
if (i > 0 && nums[i] == nums[i - 1])
    continue;
```

We only need to check each distinct number once.

For example:

```text
[18, 18, 18, 19, 91]
```

We check `18` only once instead of checking it three times.

### How do we reverse a number?

We use two operations:

- `% 10` → Extract the last digit.
- `/ 10` → Remove the last digit.

Example:

```text
num = 19
rev = 0
```

| Step | Digit (`num % 10`) | Calculation | rev |
|---|---:|---|---:|
| 1 | 9 | 0 × 10 + 9 | 9 |
| 2 | 1 | 9 × 10 + 1 | 91 |

Therefore:

```text
19 → 91
```

### How do we search the reversed number?

We use **Binary Search with `left` and `right` pointers**.

```cpp
int left = 0, right = nums.size() - 1;
```

- If `nums[mid] == rev`, the number exists.
- If `nums[mid] < rev`, search the right half.
- If `nums[mid] > rev`, search the left half.

If the reversed number is not found, the original number is our answer.

---

# C++ Solution

Your approach using sorting, number reversal, and binary search:

```cpp
class Solution {
public:
    int findMirrorException(vector<int>& nums) {

        sort(nums.begin(), nums.end());

        for (int i = 0; i < nums.size(); i++) {

            // Skip duplicates
            if (i > 0 && nums[i] == nums[i - 1])
                continue;

            // Reverse the number
            int num = nums[i];
            int rev = 0;

            while (num > 0) {
                rev = rev * 10 + num % 10;
                num /= 10;
            }

            // Search reversed number using two pointers
            int left = 0, right = nums.size() - 1;
            bool found = false;

            while (left <= right) {
                int mid = left + (right - left) / 2;

                if (nums[mid] == rev) {
                    found = true;
                    break;
                }
                else if (nums[mid] < rev) {
                    left = mid + 1;
                }
                else {
                    right = mid - 1;
                }
            }

            if (!found)
                return nums[i];
        }

        return -1;
    }
};
```

---

# Code Explanation

### 1. Sort the Array

```cpp
sort(nums.begin(), nums.end());
```

We sort the array because binary search requires sorted data.

### 2. Traverse the Array

```cpp
for (int i = 0; i < nums.size(); i++)
```

We check every distinct number in the array.

### 3. Skip Duplicates

```cpp
if (i > 0 && nums[i] == nums[i - 1])
    continue;
```

If the current number is equal to the previous number, skip it.

This avoids checking the same number multiple times.

### 4. Reverse the Number

```cpp
int num = nums[i];
int rev = 0;

while (num > 0) {
    rev = rev * 10 + num % 10;
    num /= 10;
}
```

Here:

- `num % 10` extracts the last digit.
- `rev * 10 + digit` adds that digit to the reversed number.
- `num / 10` removes the last digit.

Example:

```text
num = 19

First iteration:
rev = 0 * 10 + 9 = 9
num = 1

Second iteration:
rev = 9 * 10 + 1 = 91
num = 0
```

Now `rev = 91`.

### 5. Initialize Binary Search

```cpp
int left = 0, right = nums.size() - 1;
bool found = false;
```

- `left` represents the starting index.
- `right` represents the ending index.
- `found` tells us whether the reversed number exists.

Initially, `found = false`.

### 6. Perform Binary Search

```cpp
while (left <= right) {
    int mid = left + (right - left) / 2;

    if (nums[mid] == rev) {
        found = true;
        break;
    }
    else if (nums[mid] < rev) {
        left = mid + 1;
    }
    else {
        right = mid - 1;
    }
}
```

We compare the middle element with the reversed number.

**Three conditions:**

| Condition | Action |
|---|---|
| `nums[mid] == rev` | Number found |
| `nums[mid] < rev` | Search right half |
| `nums[mid] > rev` | Search left half |

If `left > right`, the number does not exist.

### 7. Check Whether the Number Exists

```cpp
if (!found)
    return nums[i];
```

If the reversed number is not present, return the original number.

### 8. Return -1

```cpp
return -1;
```

If every distinct number has its reverse present, return `-1`.

---

# Detailed Dry Run

**Input:**

```cpp
nums = [19, 18, 18, 18, 91];
```

After sorting:

```text
[18, 18, 18, 19, 91]
```

### Step 1: First Iteration

```text
i = 0
nums[i] = 18
```

Reverse the number:

```text
18 → 81
```

Now search for `81`.

Initial values:

```text
left = 0
right = 4
```

**Binary Search:**

| Iteration | left | right | mid | nums[mid] | Condition |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 4 | 2 | 18 | 18 < 81 → Right |
| 2 | 3 | 4 | 3 | 19 | 19 < 81 → Right |
| 3 | 4 | 4 | 4 | 91 | 91 > 81 → Left |

Now:

```text
left = 4
right = 3
```

Since `left > right`, binary search stops.

Therefore:

```text
found = false
```

Now execute:

```cpp
if (!found)
    return nums[i];
```

So:

```text
return 18;
```

**Final Output:**

```cpp
18
```

We don't need to check the remaining elements because we have already found the Mirror Exception.

---

# Time and Space Complexity

Let:
- `n` = Number of elements.
- `M` = Maximum value of an element.

### Time Complexity

| Operation | Complexity |
|---|---|
| Sorting | O(n log n) |
| Traversing distinct elements | O(n) |
| Reversing a number | O(log M) |
| Binary Search | O(log n) |

In the worst case, we check all distinct elements.

**Overall Time Complexity:**

`O(n log n + n log M)`

### Space Complexity

- No extra array or data structure is used.
- Only a few variables are used.
- Sorting may use internal stack space.

**Auxiliary Space Complexity:** `O(1)`, excluding sorting's internal stack space.

