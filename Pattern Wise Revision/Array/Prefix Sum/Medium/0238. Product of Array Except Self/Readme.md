# 📝 LeetCode 238 — Product of Array Except Self

#### Leetcode Link
[LeetCode 238 — Product of Array Except Self](https://leetcode.com/problems/product-of-array-except-self/)


#### GFG Link
[Product Array Puzzle](https://www.geeksforgeeks.org/problems/product-array-puzzle4525/1)


# Problem Statement

Given an integer array `nums`, return an array `ans` such that:

```text
ans[i] = product of all elements of nums except nums[i]
```

**Important constraints:**

* You must not use the division operator.
* The solution should run in `O(n)` time for the optimized approach.
* The output array does not count as extra space for the auxiliary-space requirement.

### Example 1

```text
Input:  nums = [1, 2, 3, 4]
Output: [24, 12, 8, 6]
```

**Explanation:**

| Index `i` | Exclude | Calculation | Answer |
| --------: | ------: | ----------- | -----: |
|         0 |       1 | `2 × 3 × 4` |     24 |
|         1 |       2 | `1 × 3 × 4` |     12 |
|         2 |       3 | `1 × 2 × 4` |      8 |
|         3 |       4 | `1 × 2 × 3` |      6 |

### Example 2

```text
Input:  nums = [-1, 1, 0, -3, 3]
Output: [0, 0, 9, 0, 0]
```

When an element is zero, the product for most positions becomes zero. The prefix-suffix approach handles zeros automatically without requiring a separate zero-counting case.

---

# Approach 1: Brute Force

## Approach

For every index `i`:

1. Initialize `product = 1`.
2. Traverse the entire array using `j`.
3. Skip the element at index `i`.
4. Multiply all other elements.
5. Store the product in `ans[i]`.

### Code

```cpp
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);

        for (int i = 0; i < n; i++) {
            int product = 1;

            for (int j = 0; j < n; j++) {
                if (i != j) {
                    product *= nums[j];
                }
            }

            ans[i] = product;
        }

        return ans;
    }
};
```

## 🔍 Code Explanation

```cpp
for (int i = 0; i < n; i++)
```

Select the element that must be excluded.

```cpp
int product = 1;
```

Initialize the product to `1`, the multiplicative identity.

```cpp
for (int j = 0; j < n; j++)
```

Traverse the entire array.

```cpp
if (i != j) {
    product *= nums[j];
}
```

Skip the element at index `i` and multiply all other elements.

```cpp
ans[i] = product;
```

Store the result for index `i`.

## 🧪 Dry Run

Input:

```text
nums = [1, 2, 3, 4]
```

**Iteration 1: `i = 0`**

Exclude `nums[0] = 1`.

```text
product = 1 × 2 × 3 × 4
        = 24

ans[0] = 24
```

**Iteration 2: `i = 1`**

Exclude `nums[1] = 2`.

```text
product = 1 × 3 × 4
        = 12

ans[1] = 12
```

**Iteration 3: `i = 2`**

Exclude `nums[2] = 3`.

```text
product = 1 × 2 × 4
        = 8

ans[2] = 8
```

**Iteration 4: `i = 3`**

Exclude `nums[3] = 4`.

```text
product = 1 × 2 × 3
        = 6

ans[3] = 6
```

Final result:

```text
ans = [24, 12, 8, 6]
```

### Complexity

* **Time:** `O(n²)` — for each of the `n` elements, we traverse the array.
* **Auxiliary space:** `O(1)` excluding the output array; `O(n)` including the output array.

### Limitation

The nested loops perform repeated multiplication. We can optimize this by storing prefix and suffix products.

---

# Approach 2: Prefix and Suffix Arrays

## Core Concept

Instead of calculating the product from scratch for every index, calculate two products:

* **Prefix product:** Product of all elements to the left of the current index.
* **Suffix product:** Product of all elements to the right of the current index.

Then:

```text
ans[i] = prefix[i] × suffix[i]
```

### Example

```text
nums = [1, 2, 3, 4]
```

**Prefix array:**

The prefix product excludes the current element and includes everything to its left.

*prefix[i] = prefix[i - 1] * nums[i - 1];*

```text
nums:    [1,  2,  3,  4]
prefix:  [1,  1,  2,  6]
```

Explanation:

* `prefix[0] = 1`: Nothing exists to the left.
* `prefix[1] = 1`: Product of `[1]`.
* `prefix[2] = 1 × 2 = 2`.
* `prefix[3] = 1 × 2 × 3 = 6`.

**Suffix array:**

The suffix product excludes the current element and includes everything to its right.

*suffix[i] = suffix[i + 1] * nums[i + 1];*

```text
nums:    [1,  2,  3,  4]
suffix:  [24, 12, 4,  1]
```

Explanation:

* `suffix[0] = 2 × 3 × 4 = 24`.
* `suffix[1] = 3 × 4 = 12`.
* `suffix[2] = 4`.
* `suffix[3] = 1`: Nothing exists to the right.

**Multiply both arrays:**

```text
prefix:  [1, 1, 2, 6]
suffix:  [24,12,4, 1]
          ↓  ↓  ↓  ↓
ans:     [24,12,8, 6]
```

## 💻 Code

```cpp
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);

        // Step 1: Prefix product
        vector<int> prefix(n);
        prefix[0] = 1;

        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] * nums[i - 1];
        }

        // Step 2: Suffix product
        vector<int> suffix(n);
        suffix[n - 1] = 1;

        for (int i = n - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] * nums[i + 1];
        }

        // Step 3: Calculate the answer
        for (int i = 0; i < n; i++) {
            ans[i] = prefix[i] * suffix[i];
        }

        return ans;
    }
};
```

## 🔍 Code Explanation

### Step 1: Initialize the prefix array

```cpp
vector<int> prefix(n);
prefix[0] = 1;
```

The first element has no elements to its left, so its prefix product is `1`.

### Step 2: Calculate prefix products

```cpp
for (int i = 1; i < n; i++) {
    prefix[i] = prefix[i - 1] * nums[i - 1];
}
```

Notice that we multiply by `nums[i - 1]`, not `nums[i]`.

This ensures that the current element is excluded.

For example:

```text
prefix[2] = prefix[1] × nums[1]
          = 1 × 2
          = 2
```

### Step 3: Initialize the suffix array

```cpp
vector<int> suffix(n);
suffix[n - 1] = 1;
```

The last element has no elements to its right, so its suffix product is `1`.

### Step 4: Calculate suffix products

```cpp
for (int i = n - 2; i >= 0; i--) {
    suffix[i] = suffix[i + 1] * nums[i + 1];
}
```

Traverse from right to left.

We multiply by `nums[i + 1]` to exclude the current element.

### Step 5: Calculate the answer

```cpp
for (int i = 0; i < n; i++) {
    ans[i] = prefix[i] * suffix[i];
}
```

Multiply the product of the left side by the product of the right side.

## 🧪 Dry Run

Input:

```text
nums = [1, 2, 3, 4]
```

**Step 1 — Prefix calculation**

Initially:

```text
prefix = [1, 0, 0, 0]
```

| `i` | Calculation                   | `prefix[i]` |
| --: | ----------------------------- | ----------: |
|   1 | `prefix[0] × nums[0] = 1 × 1` |           1 |
|   2 | `prefix[1] × nums[1] = 1 × 2` |           2 |
|   3 | `prefix[2] × nums[2] = 2 × 3` |           6 |

Result:

```text
prefix = [1, 1, 2, 6]
```

**Step 2 — Suffix calculation**

Initially:

```text
suffix = [0, 0, 0, 1]
```

| `i` | Calculation                    | `suffix[i]` |
| --: | ------------------------------ | ----------: |
|   2 | `suffix[3] × nums[3] = 1 × 4`  |           4 |
|   1 | `suffix[2] × nums[2] = 4 × 3`  |          12 |
|   0 | `suffix[1] × nums[1] = 12 × 2` |          24 |

Result:

```text
suffix = [24, 12, 4, 1]
```

**Step 3 — Multiply prefix and suffix**

| `i` | Prefix | Suffix | Answer |
| --: | -----: | -----: | -----: |
|   0 |      1 |     24 |     24 |
|   1 |      1 |     12 |     12 |
|   2 |      2 |      4 |      8 |
|   3 |      6 |      1 |      6 |

Final output:

```text
[24, 12, 8, 6]
```

### Complexity

* **Time:** `O(n)` — three linear traversals.
* **Auxiliary space:** `O(n)` for the prefix and suffix arrays, excluding the output array. Including all arrays, space is `O(n)`.

### Limitation

This approach is efficient, but it stores two additional arrays. We can eliminate those arrays by using the output array itself to store prefix products.

---

# Approach 3: Optimized — Without Extra Prefix/Suffix Arrays

## Core Concept

This is the most space-efficient of your three approaches.

Instead of creating separate prefix and suffix arrays, use `ans` to store prefix products and then multiply each position by its suffix product.

We use two variables:

* `prefix`: Stores the product of elements to the left.
* `suffix`: Stores the product of elements to the right.

**Key idea:**

```text
First traversal:  Store prefix products in ans.
Second traversal: Multiply ans by suffix products.
```

## 💻 Code

```cpp
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n, 1);

        // Step 1: Store prefix products
        int prefix = 1;

        for (int i = 0; i < n; i++) {
            ans[i] = prefix;
            prefix *= nums[i];
        }

        // Step 2: Multiply by suffix products
        int suffix = 1;

        for (int i = n - 1; i >= 0; i--) {
            ans[i] *= suffix;
            suffix *= nums[i];
        }

        return ans;
    }
};
```

## 🔍 Code Explanation

### Step 1: Initialize the answer array

```cpp
vector<int> ans(n, 1);
```

Create an array of size `n`, initialized with `1`.

### Step 2: Store prefix products

```cpp
int prefix = 1;

for (int i = 0; i < n; i++) {
    ans[i] = prefix;
    prefix *= nums[i];
}
```

At each index:

1. Store the product of all elements to the left in `ans[i]`.
2. Update `prefix` by multiplying it by the current element.

**Important:** Store the prefix before multiplying by `nums[i]`, otherwise the current element would be included in its own answer.

### Step 3: Multiply by suffix products

```cpp
int suffix = 1;

for (int i = n - 1; i >= 0; i--) {
    ans[i] *= suffix;
    suffix *= nums[i];
}
```

Traverse from right to left.

At each index:

1. Multiply the existing prefix product by `suffix`.
2. Update `suffix` by multiplying it by the current element.

Again, the answer is calculated **before** including the current element in the suffix.

---

## 🧪 Detailed Dry Run

Input:

```text
nums = [1, 2, 3, 4]
```

### Step 1: Prefix traversal

Initially:

```text
ans = [1, 1, 1, 1]
prefix = 1
```

| `i` | `nums[i]` | `ans[i] = prefix` | Updated `prefix` |
| --: | --------: | ----------------: | ---------------: |
|   0 |         1 |                 1 |      `1 × 1 = 1` |
|   1 |         2 |                 1 |      `1 × 2 = 2` |
|   2 |         3 |                 2 |      `2 × 3 = 6` |
|   3 |         4 |                 6 |     `6 × 4 = 24` |

After the first traversal:

```text
ans = [1, 1, 2, 6]
```

These are the prefix products.

### Step 2: Suffix traversal

Initialize:

```text
suffix = 1
ans = [1, 1, 2, 6]
```

Now traverse from right to left.

**Iteration 1: `i = 3`**

```text
ans[3] = ans[3] × suffix
       = 6 × 1
       = 6

suffix = suffix × nums[3]
       = 1 × 4
       = 4
```

Result:

```text
ans = [1, 1, 2, 6]
suffix = 4
```

**Iteration 2: `i = 2`**

```text
ans[2] = ans[2] × suffix
       = 2 × 4
       = 8

suffix = suffix × nums[2]
       = 4 × 3
       = 12
```

Result:

```text
ans = [1, 1, 8, 6]
suffix = 12
```

**Iteration 3: `i = 1`**

```text
ans[1] = ans[1] × suffix
       = 1 × 12
       = 12

suffix = suffix × nums[1]
       = 12 × 2
       = 24
```

Result:

```text
ans = [1, 12, 8, 6]
suffix = 24
```

**Iteration 4: `i = 0`**

```text
ans[0] = ans[0] × suffix
       = 1 × 24
       = 24

suffix = suffix × nums[0]
       = 24 × 1
       = 24
```

Final result:

```text
ans = [24, 12, 8, 6]
```

### Dry Run Summary

| Index | Prefix product stored | Suffix product applied | Final answer |
| ----: | --------------------: | ---------------------: | -----------: |
|     0 |                     1 |                     24 |           24 |
|     1 |                     1 |                     12 |           12 |
|     2 |                     2 |                      4 |            8 |
|     3 |                     6 |                      1 |            6 |

### Complexity

* **Time:** `O(n)` — two linear traversals.
* **Auxiliary space:** `O(1)` excluding the output array.
* **Output space:** `O(n)` for `ans`.

This satisfies the constant auxiliary-space requirement.

---

# Comparison of All Three Approaches

| Feature         | Brute Force             | Prefix + Suffix Arrays     | Optimized                  |
| --------------- | ----------------------- | -------------------------- | -------------------------- |
| Main technique  | Nested loops            | Prefix and suffix products | Prefix and suffix products |
| Time complexity | `O(n²)`                 | `O(n)`                     | `O(n)`                     |
| Auxiliary space | `O(1)` excluding output | `O(n)`                     | `O(1)` excluding output    |
| Extra arrays    | None                    | `prefix`, `suffix`         | None                       |
| Division used   | No                      | No                         | No                         |
| Handles zeros   | Yes                     | Yes                        | Yes                        |
