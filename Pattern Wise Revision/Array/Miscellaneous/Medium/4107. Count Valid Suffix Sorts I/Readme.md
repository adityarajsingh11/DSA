# 📝 LeetCode 4107 – Count Valid Suffix Sorts I

### LeetCode Link
[4107. Count Valid Suffix Sorts I](https://leetcode.com/problems/count-valid-suffix-sorts-i/)

**Difficulty:** Medium  
**Topics:** Array, Sorting, Prefix, Suffix, Frequency Counting

---

# Problem Statement

You are given two integer arrays `nums` and `target`, both of length `n`.

For every index `i`:

1. Take the suffix `nums[i ... n-1]`.
2. Sort that suffix in **non-increasing order (descending order)**.
3. Keep all elements before index `i` unchanged.
4. Check whether the resulting array is equal to `target`.

Return the number of indices for which the resulting array equals `target`.

### Example 1

**Input:**
```cpp
nums   = {1, 2, 3};
target = {3, 2, 1};
```

**Output:**
```cpp
1
```

**Explanation:**

Try every possible index:

```text
i = 0:  Sorting from index 0 to n-1 ,So resultant below after sorting 
[1, 2, 3] → [3, 2, 1]  ✓

i = 1:
[1, 2, 3] → [1, 3, 2]  ✗

i = 2:
[1, 2, 3] → [1, 2, 3]  ✗
```

Only index `0` produces the target.

---

# Approach 1: Brute Force (Sorting)

### Core Concept

We will try every possible starting index `i`.

For every index:

1. Make a copy of the original array.
2. Sort the suffix from `i` to `n-1` in descending order.
3. Compare the complete array with `target`.
4. If both arrays are equal, increment `count`.

### C++ Code

```cpp
class Solution {
public:
    int countSuffix(vector<int>& nums, vector<int>& target) {

        int n = nums.size();
        int count = 0;

        for (int i = 0; i < n; i++) {

            // Make a copy of original array
            vector<int> temp = nums;

            // Sort suffix in descending order
            sort(temp.begin() + i, temp.end(), greater<int>());

            // Compare with target
            if (temp == target) {
                count++;
            }
        }

        return count;
    }
};
```

### Dry Run

Input:

```cpp
nums   = {1, 5, 6, 4, 6};
target = {1, 5, 6, 6, 4};
```

**Iteration 1: i = 0**

Sort the complete array:

```text
Original: [1, 5, 6, 4, 6]

Sorted:   [6, 6, 5, 4, 1]

Target:   [1, 5, 6, 6, 4]

Not equal ❌
```

**Iteration 2: i = 1**

Prefix remains unchanged:

```text
[1] + [5, 6, 4, 6]
```

After sorting:

```text
[1, 6, 6, 5, 4]
```

Not equal ❌

**Iteration 3: i = 2**

```text
Prefix: [1, 5]
Suffix: [6, 4, 6]
```

After sorting:

```text
[1, 5, 6, 6, 4]
```

Equal to target! ✓

`count = 1`

**Iteration 4: i = 3**

```text
Prefix: [1, 5, 6]
Suffix: [4, 6]
```

After sorting:

```text
[1, 5, 6, 6, 4]
```

Equal to target! ✓

`count = 2`

**Iteration 5: i = 4**

```text
[1, 5, 6, 4, 6]
```

Not equal ❌

### Final Output

```cpp
2
```

### Complexity Analysis

Let `n` be the array length.

| Complexity | Value | Reason |
|---|---|---|
| Time | O(n² log n) | Sorting every suffix |
| Space | O(n) | Temporary array copy |

### Why TLE?

For every index, we:
- Copy an array of size `n`.
- Sort a suffix.
- Compare two arrays.

When `n = 100000`, repeating these operations becomes expensive.

**We need to avoid sorting every suffix.**

---

# Approach 2: Optimized (Frequency + Prefix + Suffix)

This is the most important approach.

Instead of actually sorting every suffix, we will mathematically determine which starting indices are valid.

### Core Concept ⭐

We need to understand three important conditions.

1. Both arrays must contain the same elements.
2. Prefix before the selected index must already match.
3. The target suffix must be in non-increasing order.

Let's understand them one by one.

## Step 1: Frequency Counting

**Important observation:**

Sorting changes the order of elements, but it never changes the elements themselves.

Example:

```text
nums   = [1, 5, 6, 4, 6]
target = [1, 5, 6, 6, 4]
```

Frequency:

| Element | nums | target |
|---|---:|---:|
| 1 | 1 | 1 |
| 4 | 1 | 1 |
| 5 | 1 | 1 |
| 6 | 2 | 2 |

Both arrays have the same frequency.

We can check this using a frequency array:

```cpp
vector<int> freq(100001, 0);

for (int i = 0; i < n; i++) {
    freq[nums[i]]++;
    freq[target[i]]--;
}
```

Why `+1` and `-1`?

- `nums[i]` increases the frequency.
- `target[i]` decreases the frequency.

If all frequencies become zero, both arrays contain exactly the same elements.

Otherwise:

```cpp
return 0;
```

Because sorting cannot change the frequency of elements.

## Step 2: Find the First Mismatch (`p`)

**Important observation:**

When we sort a suffix starting at index `i`, elements before index `i` remain unchanged.

Therefore, the prefix before `i` must already match `target`.

Example:

```text
nums   = [1, 5, 6, 4, 6]
target = [1, 5, 6, 6, 4]
```

Compare both arrays:

```text
Index:  0  1  2  3  4

nums:   1  5  6  4  6
target: 1  5  6  6  4

        ✓  ✓  ✓  ✗  ✗
```

The first mismatch occurs at index `3`.

Therefore:

```cpp
p = 3;
```

**What does `p` mean?**

It means the suffix sorting must start at or before index `3`.

Why?

If we start at index `4`, index `3` will remain unchanged, but:

```text
nums[3] = 4
target[3] = 6
```

They are different.

Therefore:

```cpp
i <= p
```
* First mismatch ko correct karne ke liye sorting us index se ya usse pehle start honi chahiye.

* Agar sorting first mismatch ke baad start hui, toh mismatch wala element unchanged reh jayega.

We can find `p` using:

```cpp
int p = n;

for (int i = 0; i < n; i++) {

    if (nums[i] != target[i]) {
        p = i;
        break;
    }
}
```

If both arrays are already identical, `p = n`.


## Step 3: Find the Last Increasing Position (`q`)

This is the most important observation.

Remember that the suffix must be sorted in **non-increasing order**.

Non-increasing means:

```text
6 >= 5 >= 4 >= 2 >= 1
```

Equal elements are allowed.

Now consider:

```text
target = [1, 5, 6, 6, 4]
```

Check adjacent elements:

| Index | target[i] | target[i+1] | Condition |
|---|---:|---:|---|
| 0 | 1 | 5 | Increasing |
| 1 | 5 | 6 | Increasing |
| 2 | 6 | 6 | Not increasing |
| 3 | 6 | 4 | Not increasing |

We are looking for the **last position where target[i] < target[i+1]**.

Here:

```cpp
q = 1;
```

Why do we need this?

Because the suffix of `target` must already be sorted in non-increasing order.

Consider:

```text
target = [1, 5, 6, 6, 4]
```

Starting at index `2`:

```text
[6, 6, 4]  ✓
```

Starting at index `1`:

```text
[5, 6, 6, 4]  ❌
```

Therefore, the starting index must be strictly greater than `q`.

```cpp
i > q;
```

Code:

```cpp
int q = -1;

for (int i = 0; i < n - 1; i++) {

    if (target[i] < target[i + 1]) {
        q = i;
    }
}
```

If the entire target is already non-increasing, `q = -1`.


## Step 4: Calculate the Answer

Now we have two conditions:

From Step 2:

```cpp
i <= p;
```

From Step 3:

```cpp
i > q;
```

Combining both:

```text
q < i <= p
```

This gives us all possible valid starting indices.

The number of valid indices is:

```cpp
max(0, min(p, n - 1) - q);
```

Why `n - 1`?

Because the last valid starting index of a non-empty suffix is `n - 1`.

```cpp
Need n-1 here Because

Input
nums = [1] , target = [1]

Output (if not using n-1)
2
Expected
1

Now here , p = 1 , q = -1  ,So  p-q = 2 which is incorrect 

So using - > min(p, n - 1) - q

= max(0, min(1, 0) - (-1))
= max(0, 0 + 1)
= max(0, 1)
= 1

```

---

# Optimized C++ Code

```cpp
class Solution {
public:
    int countSuffix(vector<int>& nums, vector<int>& target) {

        int n = nums.size();

        // Step 1: Check frequency of elements
        vector<int> freq(100001, 0);

        for (int i = 0; i < n; i++) {
            freq[nums[i]]++;
            freq[target[i]]--;
        }

        // If frequencies are different, return 0
        for (int x : freq) {
            if (x != 0)
                return 0;
        }

        // Step 2: Find first mismatch
        int p = n;

        for (int i = 0; i < n; i++) {

            if (nums[i] != target[i]) {
                p = i;
                break;
            }
        }

        // Step 3: Find last increasing position
        int q = -1;

        for (int i = 0; i < n - 1; i++) {

            if (target[i] < target[i + 1]) {
                q = i;
            }
        }

        // Step 4: Count valid starting indices
        return max(0, min(p, n - 1) - q);
    }
};
```

---

# Dry Run (Optimized Approach)

Let's take the most important example.

**Input:**

```cpp
nums   = {1, 5, 6, 4, 6};
target = {1, 5, 6, 6, 4};
```

```text
n = 5
```

## Step 1: Frequency Counting

Initially:

```cpp
freq = {0};
```

We perform:

```cpp
freq[nums[i]]++;
freq[target[i]]--;
```

Let's see each iteration.

| i | nums[i] | target[i] | Operation |
|---|---:|---:|---|
| 0 | 1 | 1 | `freq[1]++`, `freq[1]--` |
| 1 | 5 | 5 | `freq[5]++`, `freq[5]--` |
| 2 | 6 | 6 | `freq[6]++`, `freq[6]--` |
| 3 | 4 | 6 | `freq[4]++`, `freq[6]--` |
| 4 | 6 | 4 | `freq[6]++`, `freq[4]--` |

Final frequency:

| Element | Frequency |
|---|---:|
| 1 | 0 |
| 4 | 0 |
| 5 | 0 |
| 6 | 0 |

All frequencies are zero.

Therefore, both arrays contain the same elements. ✓


## Step 2: Find First Mismatch (`p`)

Code:

```cpp
int p = n;

for (int i = 0; i < n; i++) {

    if (nums[i] != target[i]) {
        p = i;
        break;
    }
}
```

Dry run:

| i | nums[i] | target[i] | Comparison |
|---|---:|---:|---|
| 0 | 1 | 1 | Equal |
| 1 | 5 | 5 | Equal |
| 2 | 6 | 6 | Equal |
| 3 | 4 | 6 | Different |

At index `3`, we find the first mismatch.

Therefore:

```cpp
p = 3;
```

**Meaning:** We cannot start sorting after index `3`.


## Step 3: Find Last Increasing Position (`q`)

Code:

```cpp
int q = -1;

for (int i = 0; i < n - 1; i++) {

    if (target[i] < target[i + 1]) {
        q = i;
    }
}
```

Target:

```text
[1, 5, 6, 6, 4]
```

Dry run:

| i | target[i] | target[i+1] | Condition | q |
|---|---:|---:|---|---:|
| 0 | 1 | 5 | 1 < 5 ✓ | 0 |
| 1 | 5 | 6 | 5 < 6 ✓ | 1 |
| 2 | 6 | 6 | 6 < 6 ✗ | 1 |
| 3 | 6 | 4 | 6 < 4 ✗ | 1 |

Final:

```cpp
q = 1;
```

**Meaning:** We must start sorting after index `1`.


## Step 4: Calculate Answer

We have:

```cpp
p = 3;
q = 1;
n = 5;
```

Formula:

```cpp
return max(0, min(p, n - 1) - q);
```

Putting values:

```text
= max(0, min(3, 4) - 1)

= max(0, 3 - 1)

= max(0, 2)

= 2
```

**Final Output:**

```cpp
2
```

---

# Visual Understanding: Which Indices Are Valid?

We know:

```text
q < i <= p
```

Putting values:

```text
1 < i <= 3
```

Possible indices:

```text
i = 2
i = 3
```

Let's verify both.

### i = 2

Original array:

```text
[1, 5, 6, 4, 6]
```

Prefix remains unchanged:

```text
[1, 5]
```

Suffix:

```text
[6, 4, 6]
```

Sort suffix in descending order:

```text
[6, 6, 4]
```

Complete array:

```text
[1, 5, 6, 6, 4]
```

Matches target. ✓

### i = 3

Prefix remains unchanged:

```text
[1, 5, 6]
```

Suffix:

```text
[4, 6]
```

Sort:

```text
[6, 4]
```

Complete array:

```text
[1, 5, 6, 6, 4]
```

Matches target. ✓

Therefore:

```text
Valid indices = {2, 3}
Answer = 2
```

---

# Why Does the Optimized Approach Work?

Remember these three conditions:

| Condition | Reason |
|---|---|
| Same frequency | Sorting cannot change elements |
| `i <= p` | Prefix before `i` must match |
| `i > q` | Target suffix must be non-increasing |

These conditions are sufficient because:

- The prefix before `i` is already equal in both arrays.
- The remaining suffixes contain exactly the same elements because the total frequencies match and the prefixes are equal.
- The target suffix is already in descending order.

Therefore, sorting the original suffix in non-increasing order produces exactly the target suffix.

---

# Time and Space Complexity

Let:
- `n` = Array length.
- `U` = Maximum possible element value (`100000`).

| Approach | Time Complexity | Space Complexity |
|---|---|---|
| Brute Force | O(n² log n) | O(n) |
| Optimized | O(n + U) | O(U) |

Since the value range is fixed at `1` to `100000`, the optimized solution is effectively linear in `n`.
