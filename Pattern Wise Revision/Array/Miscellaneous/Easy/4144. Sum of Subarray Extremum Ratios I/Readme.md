# 📝 LeetCode 4144 – Sum of Subarray Extremum Ratios I

### LeetCode Link
[4144. Sum of Subarray Extremum Ratios I](https://leetcode.com/problems/sum-of-subarray-extremum-ratios-i/)

### GFG Link
There is no exact GFG equivalent of this problem.

---

# Problem Statement

You are given an integer array `nums`.

For every possible subarray:

- Find the maximum element (`mx`).
- Find the minimum element (`mn`).
- Calculate the extremum ratio.

**Formula:**

```text
Ratio = Maximum / Minimum
      = mx / mn
```

The division must be performed exactly without rounding.

Return the sum of extremum ratios of all possible subarrays.

---

# Understanding the Question with Examples

### Example 1

**Input:**

```cpp
nums = [1, 3, 2];
```

All possible subarrays:

| Subarray | Maximum | Minimum | Ratio |
|:---|---:|---:|---:|
| [1] | 1 | 1 | 1 |
| [1, 3] | 3 | 1 | 3 |
| [1, 3, 2] | 3 | 1 | 3 |
| [3] | 3 | 3 | 1 |
| [3, 2] | 3 | 2 | 1.5 |
| [2] | 2 | 2 | 1 |

Therefore:

```text
Output = 1 + 3 + 3 + 1 + 1.5 + 1
       = 10.5
```

### Example 2

**Input:**

```cpp
nums = [3, 7];
```

| Subarray | Maximum | Minimum | Ratio |
|:---|---:|---:|---:|
| [3] | 3 | 3 | 1 |
| [3, 7] | 7 | 3 | 2.33333 |
| [7] | 7 | 7 | 1 |

Therefore:

```text
Output = 1 + 2.33333 + 1
       = 4.33333
```

### Example 3

**Input:**

```cpp
nums = [6, 6, 6, 6, 6];
```

All elements are equal.

Every subarray has:

```text
Maximum = 6
Minimum = 6
Ratio = 6 / 6 = 1
```

Total number of subarrays:

```text
n * (n + 1) / 2
= 5 * 6 / 2
= 15
```

Therefore:

```cpp
Output = 15.0;
```

---

# Core Concept ⭐

**Array Traversal + Subarray Generation + Maximum and Minimum Tracking**

We need to generate every possible subarray and calculate its maximum and minimum.

There are two approaches:

1. Brute Force Approach – O(n³)
2. Optimized Approach – O(n²)

---

# Approach 1: Brute Force

### Logic

We use three nested loops.

- First loop selects the starting index.
- Second loop selects the ending index.
- Third loop traverses the selected subarray to calculate maximum and minimum.

After finding both values, calculate:

```cpp
sum += (double)mx / mn;
```

### C++ Solution – Brute Force

```cpp
class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {
        int n = nums.size();
        double sum = 0;

        for(int i = 0; i < n; i++) {
            for(int j = i; j < n; j++) {
                int mx = INT_MIN;
                int mn = INT_MAX;

                for(int k = i; k <= j; k++) {
                    mx = max(mx, nums[k]);
                    mn = min(mn, nums[k]);
                }

                sum += (double)mx / mn;
            }
        }

        return sum;
    }
};
```

### Code Explanation

**1. Calculate Array Size**

```cpp
int n = nums.size();
```

Stores the total number of elements.

**2. Initialize Sum**

```cpp
double sum = 0;
```

Stores the sum of all subarray ratios.

We use `double` because the ratio can contain decimal values.

**3. Select Starting Index**

```cpp
for(int i = 0; i < n; i++)
```

Selects where the subarray starts.

**4. Select Ending Index**

```cpp
for(int j = i; j < n; j++)
```

Selects where the subarray ends.

**5. Initialize Maximum and Minimum**

```cpp
int mx = INT_MIN;
int mn = INT_MAX;
```

We initialize maximum with the smallest possible integer and minimum with the largest possible integer.

**6. Traverse the Subarray**

```cpp
for(int k = i; k <= j; k++)
```

Visits every element between starting index `i` and ending index `j`.

```cpp
mx = max(mx, nums[k]);
mn = min(mn, nums[k]);
```

Updates the maximum and minimum.

**7. Calculate Ratio**

```cpp
sum += (double)mx / mn;
```

Adds the current subarray's ratio to the answer.

**8. Return Answer**

```cpp
return sum;
```

---

# Approach 2: Optimized Approach

### Core Observation

In the brute force approach, we calculate maximum and minimum again for every subarray using a third loop.

But we can avoid this repeated calculation.

**Observation:**

When we extend a subarray by adding one new element, we only need to compare that element with the previous maximum and minimum.

For example:

```cpp
nums = [1, 3, 2];
```

Starting from index `0`:

| New Element | Current Subarray | Maximum | Minimum |
|:---:|:---|---:|---:|
| 1 | [1] | 1 | 1 |
| 3 | [1, 3] | 3 | 1 |
| 2 | [1, 3, 2] | 3 | 1 |

We continuously update maximum and minimum.

There is no need for a third loop.

### C++ Solution – Optimized

```cpp
class Solution {
public:
    double extremumRatioSum(vector<int>& nums) {
        int n = nums.size();
        double ans = 0;

        for(int i = 0; i < n; i++) {
            int mx = nums[i];
            int mn = nums[i];

            for(int j = i; j < n; j++) {
                mx = max(mx, nums[j]);
                mn = min(mn, nums[j]);

                ans += (double)mx / mn;
            }
        }

        return ans;
    }
};
```

---

# Code Explanation – Optimized Approach

### 1. Calculate Array Size

```cpp
int n = nums.size();
```

Stores the number of elements.

### 2. Initialize Answer

```cpp
double ans = 0;
```

Stores the sum of all extremum ratios.

### 3. Select Starting Index

```cpp
for(int i = 0; i < n; i++)
```

Each iteration selects a new starting index.

### 4. Initialize Maximum and Minimum

```cpp
int mx = nums[i];
int mn = nums[i];
```

Both maximum and minimum start with the first element of the current subarray.

**Why initialize here?**

Because every subarray starting at index `i` must contain `nums[i]`.

### 5. Expand the Subarray

```cpp
for(int j = i; j < n; j++)
```

Extends the subarray one element at a time.

### 6. Update Maximum and Minimum

```cpp
mx = max(mx, nums[j]);
mn = min(mn, nums[j]);
```

- `mx` stores the largest element found so far.
- `mn` stores the smallest element found so far.

Every time a new element is added, both values are updated if necessary.

### 7. Calculate Extremum Ratio

```cpp
ans += (double)mx / mn;
```

Calculates the current subarray's ratio and adds it to the answer.

**Why use `(double)`?**

Without type conversion, integer division would remove the decimal part.

For example:

```cpp
3 / 2 = 1
```

But:

```cpp
(double)3 / 2 = 1.5
```

### 8. Return Answer

```cpp
return ans;
```

Returns the total sum of all subarray ratios.

---

# Detailed Dry Run – Optimized Approach

**Input:**

```cpp
nums = [1, 3, 2];
```

Initially:

```text
n = 3
ans = 0
```

### Step 1: Starting Index i = 0

Initialize:

```text
mx = nums[0] = 1
mn = nums[0] = 1
```

**Iteration 1: j = 0**

```text
nums[j] = 1

mx = max(1, 1) = 1
mn = min(1, 1) = 1

Ratio = 1 / 1 = 1
ans = 1
```

Subarray: `[1]`

**Iteration 2: j = 1**

```text
nums[j] = 3

mx = max(1, 3) = 3
mn = min(1, 3) = 1

Ratio = 3 / 1 = 3
ans = 4
```

Subarray: `[1, 3]`

**Iteration 3: j = 2**

```text
nums[j] = 2

mx = max(3, 2) = 3
mn = min(1, 2) = 1

Ratio = 3 / 1 = 3
ans = 7
```

Subarray: `[1, 3, 2]`

### Step 2: Starting Index i = 1

Initialize:

```text
mx = nums[1] = 3
mn = nums[1] = 3
```

**Iteration 1: j = 1**

```text
mx = 3
mn = 3

Ratio = 3 / 3 = 1
ans = 8
```

Subarray: `[3]`

**Iteration 2: j = 2**

```text
nums[j] = 2

mx = max(3, 2) = 3
mn = min(3, 2) = 2

Ratio = 3 / 2 = 1.5
ans = 9.5
```

Subarray: `[3, 2]`

### Step 3: Starting Index i = 2

Initialize:

```text
mx = nums[2] = 2
mn = nums[2] = 2
```

**Iteration 1: j = 2**

```text
mx = 2
mn = 2

Ratio = 2 / 2 = 1
ans = 10.5
```

Subarray: `[2]`

### Final Dry Run Table

| i | j | Subarray | Max | Min | Ratio | Running Sum |
|---:|---:|:---|---:|---:|---:|---:|
| 0 | 0 | [1] | 1 | 1 | 1 | 1 |
| 0 | 1 | [1, 3] | 3 | 1 | 3 | 4 |
| 0 | 2 | [1, 3, 2] | 3 | 1 | 3 | 7 |
| 1 | 1 | [3] | 3 | 3 | 1 | 8 |
| 1 | 2 | [3, 2] | 3 | 2 | 1.5 | 9.5 |
| 2 | 2 | [2] | 2 | 2 | 1 | 10.5 |

**Final Output:**

```text
10.50000
```

---

# Why Is the Optimized Approach Better?

| Brute Force | Optimized |
|:---|:---|
| Uses 3 nested loops | Uses 2 nested loops |
| Recalculates max and min for every subarray | Maintains max and min |
| Repeated traversal | Single traversal per starting index |
| O(n³) | O(n²) |

The main improvement is removing the third loop.

---

# Important Edge Cases

### 1. Single Element

```cpp
nums = [5];
```

Only one subarray exists.

```text
Ratio = 5 / 5 = 1
Output = 1.0
```

### 2. All Elements Equal

```cpp
nums = [6, 6, 6];
```

Every ratio is 1.

Number of subarrays:

```text
3 * 4 / 2 = 6
```

Output: `6.0`

### 3. Two Elements

```cpp
nums = [3, 7];
```

Ratios:

- `[3]` = 1
- `[3, 7]` = 7 / 3
- `[7]` = 1

Output: `4.33333`

---

# Time and Space Complexity

### Brute Force Approach

| Operation | Complexity |
|:---|:---|
| Starting index | O(n) |
| Ending index | O(n) |
| Finding max and min | O(n) |

**Overall Time Complexity: O(n³)**

**Space Complexity: O(1)**

### Optimized Approach

| Operation | Complexity |
|:---|:---|
| Starting index | O(n) |
| Ending index | O(n) |
| Updating max and min | O(1) |

**Overall Time Complexity: O(n²)**

**Space Complexity: O(1)**
