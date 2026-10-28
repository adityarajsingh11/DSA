# 📝 LeetCode 4089 — Count Subarrays With Loose Bounds

**Problem Link:** [4089. Count Subarrays With Loose Bounds](https://leetcode.com/problems/count-subarrays-with-loose-bounds/)



---

# Problem Statement

Given an integer array `nums` and two integers `minK` and `maxK`, count the number of contiguous subarrays in which every element lies within the inclusive range `[minK, maxK]`.

A subarray is valid if:

`minK <= nums[i] <= maxK`

Return the total number of valid subarrays.

## Example

**Input:**

```cpp
nums = [1, 4, 7, 3]
minK = 1
maxK = 5
```

**Output:**

```text
4
```

**Explanation:**

The valid subarrays are:

```text
[1]
[1, 4]
[4]
[3]
```

The element `7` is outside the allowed range, so any subarray containing it is invalid.

**Total = 4**

---

# Method 1 — Brute Force Approach

## Intuition

Generate all possible subarrays using two nested loops.

* The outer loop `i` selects the starting index.
* The inner loop `j` selects the ending index.
* If `nums[j]` is outside the allowed range, break the inner loop.
* Otherwise, increment `ans`.

### C++ Code

```cpp
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        int n = nums.size();
        long long ans = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (nums[j] < minK || nums[j] > maxK) {
                    break;
                }

                ans++;
            }
        }

        return ans;
    }
};
```

## Dry Run

**Input:**

```text
nums = [1, 4, 7, 3]
minK = 1, maxK = 5
```

| `i` | `j` | Subarray    | Condition       | `ans` |
| --: | --: | ----------- | --------------- | ----: |
|   0 |   0 | `[1]`       | Valid           |     1 |
|   0 |   1 | `[1, 4]`    | Valid           |     2 |
|   0 |   2 | `[1, 4, 7]` | Invalid → break |     2 |
|   1 |   1 | `[4]`       | Valid           |     3 |
|   1 |   2 | `[4, 7]`    | Invalid → break |     3 |
|   2 |   2 | `[7]`       | Invalid → break |     3 |
|   3 |   3 | `[3]`       | Valid           |     4 |

**Final Answer:**

```text
4
```

## Complexity Analysis

* **Time Complexity:** `O(n²)` in the worst case, when all elements are valid.
* **Space Complexity:** `O(1)` because no additional data structure is used.

---

# Method 2 — Optimized Approach

## Pattern: Counting Subarrays Using Last Invalid Index

### Intuition

Instead of generating every subarray, count the number of valid subarrays ending at each index.

Maintain two variables:

```cpp
long long ans = 0;
int left = -1;
```

* `ans` stores the total number of valid subarrays.
* `left` stores the index of the most recent invalid element.
* `i` represents the current index.

Initially, `left = -1` because no invalid element has been encountered.

### Case 1: Current Element Is Invalid

```cpp
if (nums[i] < minK || nums[i] > maxK) {
    left = i;
}
```

Update `left` to the current index.

Any subarray ending at this index is invalid because it contains an out-of-range element.

### Case 2: Current Element Is Valid

```cpp
else {
    ans += i - left;
}
```

The number of valid subarrays ending at index `i` is:

$$
\boxed{i-left}
$$

Why?

Every starting index from `left + 1` through `i` produces a valid subarray ending at `i`.

Therefore:

$$
\text{Count} = i-(left+1)+1
$$

$$
\boxed{\text{Count}=i-left}
$$

Add this count to `ans`.

## C++ Code

```cpp
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {
        long long ans = 0;
        int left = -1;

        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] < minK || nums[i] > maxK) {
                left = i;
            }
            else {
                ans += i - left;
            }
        }

        return ans;
    }
};
```

## Detailed Dry Run

**Input:**

```text
nums = [1, 4, 7, 3]
minK = 1
maxK = 5
```

**Initially:**

```text
ans = 0
left = -1
```

| `i` | `nums[i]` | Status  | `left` | Count Added (`i - left`) | `ans` |
| --: | --------: | ------- | -----: | -----------------------: | ----: |
|   0 |         1 | Valid   |     -1 |           `0 - (-1) = 1` |     1 |
|   1 |         4 | Valid   |     -1 |           `1 - (-1) = 2` |     3 |
|   2 |         7 | Invalid |      2 |                        0 |     3 |
|   3 |         3 | Valid   |      2 |              `3 - 2 = 1` |     4 |

### Step-by-Step Explanation

**At `i = 0`:**

`nums[0] = 1` is valid.

```text
ans += 0 - (-1)
ans = 1
```

Valid subarrays ending at index `0`:

```text
[1]
```

**At `i = 1`:**

`nums[1] = 4` is valid.

```text
ans += 1 - (-1)
ans = 1 + 2 = 3
```

Valid subarrays ending at index `1`:

```text
[4]
[1, 4]
```

**At `i = 2`:**

`nums[2] = 7` is invalid because `7 > maxK`.

```text
left = 2
```

The answer remains `3`.

**At `i = 3`:**

`nums[3] = 3` is valid.

```text
ans += 3 - 2
ans = 3 + 1 = 4
```

Valid subarrays ending at index `3`:

```text
[3]
```

**Final Answer:**

```text
4
```

## Complexity Analysis

* **Time Complexity:** `O(n)` because the array is traversed once.
* **Space Complexity:** `O(1)` because only a constant number of variables are used.

---

# Brute Force vs. Optimized

| Feature          | Brute Force                        | Optimized                                  |
| ---------------- | ---------------------------------- | ------------------------------------------ |
| Technique        | Nested loops                       | Single traversal                           |
| Main idea        | Count valid subarrays individually | Count valid subarrays ending at each index |
| Time Complexity  | `O(n²)`                            | `O(n)`                                     |
| Space Complexity | `O(1)`                             | `O(1)`                                     |
| Key variable     | `i`, `j`                           | `left`, `i`, `ans`                         |
| Best use         | Understanding the problem          | Efficient solution                         |
