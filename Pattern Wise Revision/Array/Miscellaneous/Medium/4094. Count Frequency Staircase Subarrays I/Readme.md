# 📝 LeetCode 4094 — Count Frequency Staircase Subarrays I

### LeetCode Link

[4094. Count Frequency Staircase Subarrays I](https://leetcode.com/problems/count-frequency-staircase-subarrays-i/)

### GFG Link

No exact equivalent identified.

---

# Problem Statement

You are given an integer array `nums`.

A subarray is called a **frequency staircase** if the frequencies of its distinct elements, ordered by their first appearance, are exactly:

`[1, 2, 3, ..., k]`

where `k` is the number of distinct elements in the subarray.

Return the total number of frequency staircase subarrays.

A subarray is a contiguous, non-empty part of an array.

## Example

**Input:**

```cpp
nums = [5, 8, 8, 2, 2, 2];
```

**Output:**

```text
9
```

**Explanation:**

Six single-element subarrays are valid because their only element occurs once.

Three longer subarrays are also valid:

```text
[5, 8, 8]          → Frequencies [1, 2]
[8, 2, 2]          → Frequencies [1, 2]
[5, 8, 8, 2, 2, 2] → Frequencies [1, 2, 3]
```

Total = `6 + 3 = 9`.

---

# Core Concept ⭐

**Pattern: Brute Force + Hash Map + Frequency Counting**

We use three important concepts:

### `freq` — Store element frequencies

```cpp
unordered_map<int, int> freq;
```

Example:

```text
Subarray = [5, 8, 8]

freq[5] = 1
freq[8] = 2
```

### `order` — Store distinct elements in first-appearance order

```cpp
vector<int> order;
```

For:

```text
Subarray = [5, 8, 8, 2, 2, 2]
```

We get:

```text
order = [5, 8, 2]
```

Each distinct element is stored only once.

### `ans` — Count valid subarrays

```cpp
int ans = 0;
```

Whenever a subarray satisfies the frequency staircase condition, increment `ans`.

---

# C++ Solution

```cpp
class Solution {
public:
    int countStaircase(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;

        for (int i = 0; i < n; i++) {
            unordered_map<int, int> freq;
            vector<int> order;

            for (int j = i; j < n; j++) {

                // Store a new distinct element
                if (freq[nums[j]] == 0) {
                    order.push_back(nums[j]);
                }

                // Update its frequency
                freq[nums[j]]++;

                bool valid = true;

                // Check the frequency staircase
                for (int k = 0; k < order.size(); k++) {
                    if (freq[order[k]] != k + 1) {
                        valid = false;
                        break;
                    }
                }

                if (valid) {
                    ans++;
                }
            }
        }

        return ans;
    }
};
```

---

# Code Explanation

## Outer loop — Choose the starting index

```cpp
for (int i = 0; i < n; i++)
```

Every subarray has a starting index.

For example:

```text
nums = [5, 8, 8, 2, 2, 2]

i = 0 → Start from 5
i = 1 → Start from the first 8
i = 2 → Start from the second 8
...
```

For every new starting index, we create a fresh frequency map and order vector.

```cpp
unordered_map<int, int> freq;
vector<int> order;
```

## Inner loop — Extend the subarray

```cpp
for (int j = i; j < n; j++)
```

The ending index `j` moves forward, generating every subarray starting at `i`.

For `i = 0`:

```text
j = 0 → [5]
j = 1 → [5, 8]
j = 2 → [5, 8, 8]
j = 3 → [5, 8, 8, 2]
...
```

## Store new distinct elements

```cpp
if (freq[nums[j]] == 0) {
    order.push_back(nums[j]);
}
```

If the current element's frequency is zero, it has not appeared in this subarray yet.

Add it to `order`.

For example:

```text
Current element = 8

Before:
order = [5]
freq[8] = 0

After:
order = [5, 8]
```

If `8` appears again, it is not added to `order` again.

## Update frequency

```cpp
freq[nums[j]]++;
```

Every time an element appears, increase its frequency.

For `[5, 8, 8]`:

```text
freq[5] = 1
freq[8] = 2
```

## Check whether the subarray is valid

```cpp
bool valid = true;

for (int k = 0; k < order.size(); k++) {
    if (freq[order[k]] != k + 1) {
        valid = false;
        break;
    }
}
```

This is the most important part.

The required frequencies are:

| `k` | Distinct element position | Required frequency |
| --: | ------------------------- | -----------------: |
|   0 | First                     |                  1 |
|   1 | Second                    |                  2 |
|   2 | Third                     |                  3 |
|   3 | Fourth                    |                  4 |

Because indexing starts at zero, we use `k + 1`.

**Important distinction:**

* `order[k]` gives the element.
* `freq[order[k]]` gives its frequency.
* `k + 1` gives the required frequency.

For `[5, 8, 8]`:

```text
order = [5, 8]

freq[5] = 1 → Required 1 → Valid
freq[8] = 2 → Required 2 → Valid
```

The subarray is valid, so:

```cpp
ans++;
```

If any frequency does not match, `valid` becomes `false`.

---

# Dry Run

Consider:

```cpp
nums = [5, 8, 8, 2, 2, 2];
```

Let's fix `i = 0` and extend `j`.

| `j` | Subarray             | Frequencies in first-appearance order | Result  |
| --: | -------------------- | ------------------------------------- | ------- |
|   0 | `[5]`                | `[1]`                                 | Valid   |
|   1 | `[5, 8]`             | `[1, 1]`                              | Invalid |
|   2 | `[5, 8, 8]`          | `[1, 2]`                              | Valid   |
|   3 | `[5, 8, 8, 2]`       | `[1, 2, 1]`                           | Invalid |
|   4 | `[5, 8, 8, 2, 2]`    | `[1, 2, 2]`                           | Invalid |
|   5 | `[5, 8, 8, 2, 2, 2]` | `[1, 2, 3]`                           | Valid   |

For `i = 0`, we find **3 valid subarrays**.

The complete array contains:

* 6 single-element valid subarrays.
* 2 valid subarrays of length 3: `[5, 8, 8]` and `[8, 2, 2]`.
* 1 valid subarray containing the entire array.

Therefore:

```text
ans = 6 + 2 + 1
    = 9
```

**Output: `9`**

---

# Why Do We Need Three Loops?

| Loop                | Purpose                                     |
| ------------------- | ------------------------------------------- |
| Outer loop `i`      | Choose the starting index                   |
| Inner loop `j`      | Choose the ending index and build subarrays |
| Validation loop `k` | Check every distinct element's frequency    |

The first two loops generate all possible subarrays. The third loop checks whether each subarray is a frequency staircase.

---

# Time and Space Complexity

Let `n` be the length of `nums`.

**Time Complexity: `O(n³)`**

* There are `O(n²)` possible subarrays.
* Checking the frequencies can take up to `O(n)` time per subarray.
* Therefore, the worst-case time complexity is `O(n³)`.

**Space Complexity: `O(n)`**

The frequency map and `order` vector can each store up to `n` distinct elements.
