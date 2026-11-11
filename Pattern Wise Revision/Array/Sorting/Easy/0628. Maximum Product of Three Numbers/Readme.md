# LeetCode 628 – Maximum Product of Three Numbers

**LeetCode Link:** [628. Maximum Product of Three Numbers](https://leetcode.com/problems/maximum-product-of-three-numbers/)

# Problem Statement

Given an integer array `nums`, find three numbers whose product is maximum and return that maximum product.

### Examples

**Example 1:**

```cpp
Input: nums = {1, 2, 3}
Output: 6
```

Explanation: 1 × 2 × 3 = 6.

**Example 2:**

```cpp
Input: nums = {1, 2, 3, 4}
Output: 24
```

Explanation: 2 × 3 × 4 = 24.

**Example 3:**

```cpp
Input: nums = {-100, -98, -1, 2, 3, 4}
Output: 39200
```

Explanation: (-100) × (-98) × 4 = 39200.

---

# Core Concept

**Sorting + Greedy + Negative Numbers**

The important concept in this question is that multiplying two negative numbers gives a positive result.

For example:

```cpp
(-100) * (-98) = 9800
```

Therefore, we cannot simply select the three largest numbers.


---

# Why the Original Approach Fails?

Original approach:

```cpp
sort(nums.begin(), nums.end(), greater<int>());

int product = 1;

for(int i = 0; i < 3; i++) {
    product = product * nums[i];
}

return product;
```

For the input:

```cpp
nums = {-100, -98, -1, 2, 3, 4};
```

Descending order:

```cpp
{4, 3, 2, -1, -98, -100}
```

Your code selects:

```cpp
4 * 3 * 2 = 24
```

But the maximum product is:

```cpp
(-100) * (-98) * 4 = 39200
```

**Reason:** Two negative numbers can create a large positive product.

---

# Approach – Using Sorting

First, sort the array in ascending order.

After sorting, we have two possible cases.

## Case 1: Three Largest Numbers

Take the three largest elements.

```cpp
nums[n-1] * nums[n-2] * nums[n-3]
```

## Case 2: Two Smallest + One Largest

Take the two smallest elements (which may be negative) and the largest element.

```cpp
nums[0] * nums[1] * nums[n-1]
```

Finally, return the maximum of both cases.


---

# C++ Code

```cpp
class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());

        int n = nums.size();

        int case1 = nums[n-1] * nums[n-2] * nums[n-3];

        int case2 = nums[0] * nums[1] * nums[n-1];

        return max(case1, case2);
    }
};
```

---

# Dry Run

**Input:**

```cpp
nums = {-100, -98, -1, 2, 3, 4};
```

After sorting in ascending order:

```cpp
{-100, -98, -1, 2, 3, 4}
```

### Case 1: Three Largest Numbers

```cpp
case1 = nums[n-1] * nums[n-2] * nums[n-3];

case1 = 4 * 3 * 2;

case1 = 24;
```

### Case 2: Two Smallest + One Largest

```cpp
case2 = nums[0] * nums[1] * nums[n-1];

case2 = -100 * -98 * 4;

case2 = 39200;
```

### Final Answer

```cpp
return max(24, 39200);
```

**Output:**

```cpp
39200
```

---

# Understanding Important Lines

**1. Sort the array**

```cpp
sort(nums.begin(), nums.end());
```

Sorts the array in ascending order.

**2. Find the three largest elements**

```cpp
nums[n-1] * nums[n-2] * nums[n-3]
```

The last three elements are the three largest numbers.

**3. Find two smallest and one largest**

```cpp
nums[0] * nums[1] * nums[n-1]
```

The first two elements are the smallest, and the last element is the largest.

**4. Compare both cases**

```cpp
return max(case1, case2);
```

Returns whichever product is greater.



---

# Time and Space Complexity

| Complexity | Value |
|---|---|
| Time Complexity | O(n log n) |
| Auxiliary Space | O(1) excluding sorting implementation's internal stack |

Sorting takes O(n log n), and checking both cases takes O(1).
